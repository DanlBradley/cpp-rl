//
// Created by Daniel Bradley on 12/10/25.
//

#ifndef CPP_RL_HELPERS_H
#define CPP_RL_HELPERS_H

#include <vector>
#include <string>
int RandomRange(int min, int max);
double RandomRange(double min, double max);
double NormalDistribution(double mean, double stddev);

void SaveVectorToCSV(const std::vector<double>& data,
                     const std::string& filename,
                     const std::string& column_name = "value");


#endif //CPP_RL_HELPERS_H

