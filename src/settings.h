#pragma once

#include <math.h>

#define WINDOW_HEIGHT 720
#define WINDOW_WIDTH 1024
#define FRAME_HEIGHT static_cast<int>(WINDOW_HEIGHT / 4)
#define FRAME_WIDTH static_cast<int>(WINDOW_WIDTH / 4)

#define MAX_SPEED 1.5f
#define MAX_AGE 2000
#define MIN_COUNT_BACTERIA 10
#define MAX_ENERGY 1000.f
#define MAX_ROTATION_SPEED M_PI / 2
#define SPLIT_COST MAX_ENERGY / 4
#define MAX_AGE_TO_SPLIT (MAX_AGE * 2) / 3
#define MIN_AGE_TO_SPLIT 50
#define SENSOR_DISTANCE 5

