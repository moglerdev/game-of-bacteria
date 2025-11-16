#pragma once

#include <math.h>

namespace perlin {
    // Diese Funktion berechnet den Wert des Perlin noise für den Punkt (x, y)
    // Das Ergebnis liegt im Intervall [-1/sqrt(2), 1/sqrt(2)]
    float perlin(float x, float y);
}
