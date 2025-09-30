// Sensor.h
#pragma once
#include <atomic>
#include <vector>

struct Sensor {
    int id;
    float x, y;
    std::atomic<float> temperature;
    std::vector<int> neighbors;
};
