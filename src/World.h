#pragma once

#include <array>
#include <SDL3/SDL.h>

#include "settings.h"
#define PERLIN_SCALE (1.0f / sqrtf(2.0f))
#include <random>

#include "perlin.h"

namespace bacteria
{
    class World {
        SDL_Texture* map_texture = nullptr;
        std::array<uint32_t, FRAME_WIDTH * FRAME_HEIGHT> map_pixels;
        std::array<char, FRAME_WIDTH * FRAME_HEIGHT> map;

        void let_it_grow(int x, int y) {
            char value = get_map_type(x, y);
            float r = rand();
            if (value == 1 && r < RAND_MAX / 2048) {
                set_map_type(x, y, 2);
            }
        }
        
        public:
        World(SDL_Renderer* renderer) {
            for(float y = 0; y < FRAME_HEIGHT; ++y) {
                for(float x = 0; x < FRAME_WIDTH; ++x) {
                    float value = perlin::perlin(x / 32, y / 32);
                    int type;
                    if (value < -.1) {
                        type = 0; // Water
                    } else if (value < 0) {
                        type = 1; //Sand
                    } else if (value < 0.3) {
                        type = 2; // Grass
                    } else {
                        type = 3; // Stone
                    }
                    map.at((int)y * FRAME_WIDTH + (int)x) = type;
                }
            }
            map_texture = SDL_CreateTexture(
                renderer,
                SDL_PIXELFORMAT_RGBA8888,
                SDL_TEXTUREACCESS_STREAMING,
                FRAME_WIDTH,
                FRAME_HEIGHT
            );
            SDL_SetTextureScaleMode(map_texture, SDL_SCALEMODE_NEAREST);
        }

        char get_map_type(int x, int y) {
            int xi = x;
            int yi = y;

            if (xi >= FRAME_WIDTH || xi < 0 ||
                 yi >= FRAME_HEIGHT || yi < 0) {
                    return 0;
            }
            int i = yi * FRAME_WIDTH + xi;
            return map.at(i);
        }

        void set_map_type(int x, int y, char value) {
            int xi = x;
            int yi = y;

            if (xi >= FRAME_WIDTH || xi < 0 ||
                 yi >= FRAME_HEIGHT || yi < 0) {
                return;
            }
            int i = yi * FRAME_WIDTH + xi;
            map[i] = value;
        }

        float get_max_speed(float x, float y) {
            float max_speed = MAX_SPEED;
            char type = get_map_type(x, y);

            switch (type) {
                case 0: max_speed = MAX_SPEED / 4; break;
                case 1: max_speed = MAX_SPEED / 2; break;
                case 3: max_speed = MAX_SPEED / 3; break;
            }

            return max_speed;
        }

        float get_max_speed(SDL_FRect* rect) {
            float x = rect->x + rect->w / 2;
            float y = rect->y + rect->h / 2;
            return get_max_speed(x, y);
        }
        
        bool eatable(float x, float y) {
            char type = get_map_type(x, y);
            return type == 2;
        }

        bool eatable(SDL_FRect* rect) {
            float x = rect->x + rect->w / 2;
            float y = rect->y + rect->h / 2;
            return eatable(x, y);
        }

        void eat(float x, float y) {
            set_map_type(x, y, 1);
        }

        void eat(SDL_FRect* rect) {
            float x = rect->x + rect->w / 2;
            float y = rect->y + rect->h / 2;
            eat(x, y);
        }
        
        void update() {
            for(float y = 0; y < FRAME_HEIGHT; ++y) {
                for(float x = 0; x < FRAME_WIDTH; ++x) {
                    char value = get_map_type(x, y);
                    if (value == 2) {
                        let_it_grow(x, y-1);
                        let_it_grow(x, y+1);
                        let_it_grow(x-1, y);
                        let_it_grow(x+1, y);
                    }
                }
            }
        }

        void render(SDL_Renderer* renderer) {
            for (int i = 0; i < map.size(); ++i) {
                int type = map[i];
                uint32_t color;
                switch(type) {
                    case 0: color = 0x0f5e9cff; break; // Water 
                    case 1: color = 0xf6d7b0ff; break; //Sand
                    case 2: color = 0x136d15ff; break; // Grass
                    case 3: color = 0x9B9B9Bff; break; // Stone
                }
                map_pixels[i] = color;
            }
            SDL_UpdateTexture(map_texture, nullptr, map_pixels.cbegin(), FRAME_WIDTH * sizeof(Uint32));
            SDL_RenderTexture(renderer, map_texture, nullptr, nullptr);
        }
    };
} // namespace bacteria
