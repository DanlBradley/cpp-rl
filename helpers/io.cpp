//
// Created by Daniel Bradley on 12/10/25.
//

#include <fstream>
#include <vector>
#include <string>
#include <iostream>

void SaveVectorToCSV(const std::vector<double>& data,
                     const std::string& filename,
                     const std::string& column_name) {
    std::ofstream outfile(filename);

    if (!outfile.is_open()) {
        std::cerr << "Error: Could not open file " << filename << std::endl;
        return;
    }

    // Write header
    outfile << column_name << "\n";

    // Write data
    for (const auto& value : data) {
        outfile << value << "\n";
    }

    outfile.close();
    std::cout << "Saved " << data.size() << " rows to " << filename << std::endl;
}