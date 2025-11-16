#pragma once
#include <SDL3/SDL.h>
#include <torch/torch.h>
#include <memory>
#include <math.h>

#include "Brain.h"
#include "settings.h"
#include "World.h"

namespace bacteria
{
    class Bacteria {
        private:
        SDL_FRect box;
        std::unique_ptr<Brain> brain;

        // Stats
        int age = 0; // alter per tick
        int generation = 0; // welche generation das bacterium ist
        int energy = MAX_ENERGY; // enery wird bei jedem tick verringert und beim essen erhöt, bei 0 stirbt die zelle und bei vermeren kostet energy
        uint32_t color; // Farbe um die Zelle zu erkennen

        float rad = 0.f;

        public:
        Bacteria(float x, float y, uint32_t color) : box({ x, y, 3, 3 }), brain(std::make_unique<Brain>()), color(color) {
        }

        Bacteria(const Bacteria& other)   // ruft Brain-Copy-Constr auf!
        {
            // primitive Werte einfach kopieren
            box = other.box;
            rad = other.rad;
            energy = other.energy;
            color = other.color;
            generation = other.generation;
            brain = std::make_unique<Brain>(*other.brain);
        }

        int get_age() const {
            return age;
        }

        int get_generation() const {
            return generation;
        }

        int get_energy() const {
            return energy;
        }

        Bacteria get_child() {
            Bacteria child(*this);

            // Kind ist junge Zelle
            child.age = 0;

            // Generation erhöhen
            child.generation = this->generation + 1;
            
            // Energie richtig verteilen
            int energy_share = this->energy / 2;  // faire Teilung
            child.energy = energy_share;
            this->energy -= energy_share + SPLIT_COST;
                    
            float max_delta = 5.0f * (M_PI / 180.0f);  // convert 5° → radians
            float delta = ((rand() / (float)RAND_MAX) * 2.0f - 1.0f) * max_delta;
            child.rad += delta;
            // keep angle in [-π, π]
            child.rad = fmod(child.rad + M_PI, 2*M_PI);
            if (child.rad < 0) child.rad += 2*M_PI;
            child.rad -= M_PI;

            child.brain->mutate(0.02f, 0.08f); // leichte Mutation
            
            return child;
        }

        SDL_FRect get_rect() const {
            return box;
        }

        inline float normalize_angle(float a) {
            a = fmod(a, 2*M_PI);
            if (a < 0) a += 2*M_PI;
            return a;
        }

        // -1 die, 0 nothign, 1 eat, 2 split
        int update(World* world)
        {
            age++;
            float sen_x = sin(rad) * SENSOR_DISTANCE + box.x + box.w / 2;
            float sen_y = cos(rad) * SENSOR_DISTANCE + box.y + box.h / 2;

            // ------------------------
            // Normalize inputs
            // ------------------------
            float age_norm     = age / MAX_AGE;                 // langsamer altern
            float energy_norm  = energy / MAX_ENERGY;
            float eatable_norm = world->eatable(&box) ? 1.f : 0.f;
            float rad_norm   = rad / (2 * M_PI); // stabilisieren
            float max_speed_norm = world->get_max_speed(&box) / MAX_SPEED;
            float sensor_eatable_norm = world->eatable(sen_x, sen_y) ? 1.f : 0.f;
            float sensor_max_speed_norm = world->get_max_speed(sen_x, sen_y) / MAX_SPEED;

            torch::Tensor input = torch::tensor({
                age_norm,
                energy_norm,
                eatable_norm,
                rad_norm,
                max_speed_norm,
                sensor_eatable_norm,
                sensor_max_speed_norm
            }).unsqueeze(0);

            torch::Tensor output = brain->forward(input);

            float eat = output[0].item<float>();
            float turn = output[1].item<float>();
            float forward = output[2].item<float>();
            float split = output[3].item<float>();
            bool eating = eat > 0.5f && eatable_norm > 0.f;
            // ------------------------
            // Eating
            // ------------------------
            if (eating) {
                energy += MAX_ENERGY / 32;               // ESSEN belohnen!
                if (energy > MAX_ENERGY)
                    energy = MAX_ENERGY;
                world->eat(&box);
            }

            // ------------------------
            // Movement
            // ------------------------
            rad = normalize_angle(rad + turn * MAX_ROTATION_SPEED);

            float speed = forward * world->get_max_speed(&box);

            float dx = sin(rad) * speed;
            float dy = cos(rad) * speed;

            box.x += dx;
            box.y += dy;

            if (box.x > FRAME_WIDTH) {
                box.x = FRAME_WIDTH;
            } else if (box.x < 0) {
                box.x = 0;
            }
            if (box.y > FRAME_HEIGHT) {
                box.y = FRAME_HEIGHT;
            } else if (box.y < 0) {
                box.y = 0;
            }

            // ------------------------
            // Energy cost
            // ------------------------
            energy -= fabs(forward) * (MAX_ENERGY / 64) + age_norm * (MAX_ENERGY / 48);

            if (split > .5 && energy > SPLIT_COST && MIN_AGE_TO_SPLIT < age && age < MAX_AGE_TO_SPLIT) {
                return 2;
            }

            if (energy <= 0 || age > MAX_AGE) {
                return -1;     // TOD
            }

            return eating ? 1 : 0;
        }

        void render(SDL_Renderer *renderer) const {
            uint8_t r = (color >> 24) & 0xFF;
            uint8_t g = (color >> 16) & 0xFF;
            uint8_t b = (color >> 8 ) & 0xFF;
            SDL_SetRenderDrawColorFloat(renderer, 0.f, 0.f, 0.f, 1.f);
            
            float sen_x = sin(rad) * SENSOR_DISTANCE + box.x + box.w / 2;
            float sen_y = cos(rad) * SENSOR_DISTANCE + box.y + box.h / 2;
            SDL_RenderPoint(renderer, sen_x, sen_y);
            SDL_RenderLine(renderer, sen_x, sen_y, box.x + box.w / 2, box.y + box.h / 2);
            
            SDL_SetRenderDrawColor(renderer, r, g, b, 255);
            SDL_RenderFillRect(renderer, &box);
        }
    };
} // namespace bubble
