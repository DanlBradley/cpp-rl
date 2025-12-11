//
// Created by Daniel Bradley on 12/10/25.
//

#include <random>

static std::mt19937& get_generator() {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    return gen;
}

int RandomRange(int min, int max) {
    std::uniform_int_distribution<> dist(min, max);
    return dist(get_generator());
}

double RandomRange(double min, double max) {
    std::uniform_real_distribution<> dist(min, max);
    return dist(get_generator());
}

double NormalDistribution(double mean, double stddev) {
    std::normal_distribution<double> dist(mean, stddev);
    return dist(get_generator());
}