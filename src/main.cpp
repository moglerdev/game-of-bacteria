/* clear.c ... */

/*
 * This example code creates an SDL window and renderer, and then clears the
 * window to a different color every frame, so you'll effectively get a window
 * that's smoothly fading between colors.
 *
 * This code is public domain. Feel free to use it for any purpose!
 */

#define SDL_MAIN_USE_CALLBACKS 1  /* use the callbacks instead of main() */
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <array>
#include <iostream>
#include <vector>
#include <torch/torch.h>
#include <random>

#include "Bacteria.h"
#include "settings.h"
#include "World.h"

/* We will use this renderer to draw into this window every frame. */
static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;


std::vector<std::unique_ptr<bacteria::Bacteria>> bacterias;
void add_bacteria() {
    uint32_t color =
        ((128 + rand() % 128) << 24) |  // R: 128–255
        ((128 + rand() % 128) << 16) |  // G
        ((128 + rand() % 128) << 8 ) |  // B
        0xFF;
    float x = static_cast<float>(rand() % FRAME_WIDTH);
    float y = static_cast<float>(rand() % FRAME_HEIGHT);
    bacterias.push_back(
        std::make_unique<bacteria::Bacteria>(x, y, color)
    );
}

bacteria::World* world;

void print_stats(int age, int gen) {
    std::cout << "Oldest Age:" << age << "\tOldest Generation:" << gen << "\r" << std::flush;
}

void update_bacterias() {
    std::vector<std::unique_ptr<bacteria::Bacteria>> new_children;
    new_children.reserve(16);

    std::vector<std::unique_ptr<bacteria::Bacteria>> survivors;
    survivors.reserve(bacterias.size());

    static int oldest_gen = 0;
    static int oldest_age = 0;

    for (auto& b : bacterias) {
        int status = b->update(world);

        if (status == -1) {
            // Delete → do nothing
            continue;
        }

        if (status == 2) {
            // Bacteria splits → add child later
            new_children.push_back(
                std::make_unique<bacteria::Bacteria>(b->get_child())
            );
        }

        if (b->get_age() > oldest_age) {
            oldest_age = b->get_age();
            print_stats(oldest_age, oldest_gen);
        }
        if (b->get_generation() > oldest_gen) {
            oldest_gen = b->get_generation();
            print_stats(oldest_age, oldest_gen);
        }

        // Bacteria survives2) 
        survivors.push_back(std::move(b));
    }

    // Replace vector contents
    bacterias = std::move(survivors);

    if (bacterias.size() < MIN_COUNT_BACTERIA) {
        for (int i = 0; i < MIN_COUNT_BACTERIA; ++i) 
            add_bacteria();
    }

    // Add all children
    for (auto& c : new_children)
        bacterias.push_back(std::move(c));
}

/* This function runs once at startup. */
SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    auto device = torch::kCPU;
    if (torch::cuda::is_available()) {
        device = torch::kCUDA;      // ROCm nutzt hier die CUDA-API
    }

    std::cout << "CUDA available? " << torch::cuda::is_available() << "\n";
    std::cout << "Using device: " << (device == torch::kCUDA ? "CUDA/HIP" : "CPU") << "\n";
    
    SDL_SetAppMetadata("ExampleSDL_RenderPoint Renderer Clear", "1.0", "com.example.renderer-clear");

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!SDL_CreateWindowAndRenderer("Game Of Life", WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_RESIZABLE, &window, &renderer)) {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    SDL_SetRenderLogicalPresentation(renderer, FRAME_WIDTH, FRAME_HEIGHT, SDL_LOGICAL_PRESENTATION_STRETCH);

    world = new bacteria::World(renderer);

    return SDL_APP_CONTINUE;  /* carry on with the program! */
}

/* This function runs when a new event (mouse input, keypresses, etc) occurs. */
SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;  /* end the program, reporting success to the OS. */
    }
    if (event->type == SDL_EVENT_KEY_DOWN) {
        if (event->key.scancode == SDL_SCANCODE_SPACE) {
        }
    }
    return SDL_APP_CONTINUE;  /* carry on with the program! */
}

SDL_AppResult SDL_AppIterate(void *appstate)
{
    Uint64 frameStart = SDL_GetTicks();   // milliseconds

    static int grow_timer = 0;
    if (++grow_timer % 20) { // alle 10 Frames
        world->update();
    }
    update_bacterias();

    world->render(renderer);
    for (const auto& b : bacterias) {
        b->render(renderer);
    }
    SDL_RenderPresent(renderer);

    Uint64 frameTime = SDL_GetTicks() - frameStart;
    Uint32 target = 1000 / 60; // 16.666 ms

    if (frameTime < target)
        SDL_Delay(target - frameTime);

    return SDL_APP_CONTINUE;
}

/* This function runs once at shutdown. */
void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    /* SDL will clean up the window/renderer for us. */
}

