#pragma once
#include <torch/torch.h>

namespace bacteria
{
    struct Brain : torch::nn::Module {
        torch::nn::Linear fc1{nullptr};
        torch::nn::Linear fc2{nullptr};
        torch::nn::Linear out{nullptr};

        Brain() {
            fc1 = register_module("fc1", torch::nn::Linear(7, 16));
            fc2 = register_module("fc2", torch::nn::Linear(16, 16));
            out = register_module("out", torch::nn::Linear(16, 4));
        }

        Brain(const Brain& other)
        {
            // Layer registrieren
            fc1 = register_module("fc1", torch::nn::Linear(7, 16));
            fc2 = register_module("fc2", torch::nn::Linear(16, 16));
            out = register_module("out", torch::nn::Linear(16, 4));

            torch::NoGradGuard no_grad;
            // Parameter kopieren
            fc1->weight = other.fc1->weight.clone();
            fc1->bias   = other.fc1->bias.clone();

            fc2->weight = other.fc2->weight.clone();
            fc2->bias   = other.fc2->bias.clone();

            out->weight = other.out->weight.clone();
            out->bias   = other.out->bias.clone();
        }

        // --- Mutation operator ---
        void mutate(float rate = 0.05f, float strength = 0.1f) {
            torch::NoGradGuard no_grad;

            auto mutate_tensor = [&](torch::Tensor& t)
            {
                // 1) Bernoulli-Maske: Welche Parameter werden mutiert?
                auto mask = torch::rand_like(t) < rate;  

                // 2) Noise: kleine gauss-verteilung
                auto noise = torch::randn_like(t) * strength;

                // 3) Mutation: nur dort hinzufügen, wo mask == 1
                t.add_(noise * mask);
            };

            mutate_tensor(fc1->weight);
            mutate_tensor(fc1->bias);

            mutate_tensor(fc2->weight);
            mutate_tensor(fc2->bias);

            mutate_tensor(out->weight);
            mutate_tensor(out->bias);
        }

        torch::Tensor forward(torch::Tensor x) {
            x = torch::relu(fc1->forward(x));
            x = torch::relu(fc2->forward(x));

            torch::Tensor y = out->forward(x);

            // Aufsplitten & Aktivierungen
            torch::Tensor eat     = torch::sigmoid(y[0][0]);     // 0-1
            torch::Tensor turn    = torch::tanh(y[0][1]);        // -1 bis +1
            torch::Tensor forward = torch::sigmoid(y[0][2]);     // 0-1
            torch::Tensor split = torch::sigmoid(y[0][3]);     // 0-1

            return torch::stack({eat, turn, forward, split});
        }
    };
} // namespace nn
