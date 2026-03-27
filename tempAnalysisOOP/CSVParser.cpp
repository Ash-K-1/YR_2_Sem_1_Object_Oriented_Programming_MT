#include "CSVParser.h"
#include <fstream>
#include <sstream>
#include <iostream>

/** Written by myself and code learnt from coursera */

std::map<std::string, std::map<std::string, std::vector<double>>> CSVParser::parse(const std::string& filename) {
    std::map<std::string, std::map<std::string, std::vector<double>>> data;
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Could not open the file: " << filename << std::endl;    //cerr is used as it is unbuffered and displayed
        return data;
    }

    std::string line;
    std::vector<std::string> countryCodes;

    // Read header line to get country codes
    if (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string header;
        std::getline(ss, header, ','); // Skip utc_timestamp header
        while (std::getline(ss, header, ',')) {
            size_t pos = header.find("_temperature");
            if (pos != std::string::npos) {
                countryCodes.push_back(header.substr(0, pos));
            }
            else {
                std::cerr << "Error: Invalid header format in CSV." << std::endl;
                return data;
            }
        }
    }
    else {
        std::cerr << "Error: CSV file is empty or has an invalid format." << std::endl;
        return data;
    }

    // Read data lines
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string timestamp;
        std::getline(ss, timestamp, ',');
        for (size_t i = 0; i < countryCodes.size(); ++i) {
            std::string token;
            if (std::getline(ss, token, ',')) {
                try {
                    double temperature = std::stod(token);
                    data[countryCodes[i]][timestamp].push_back(temperature);
                }
                catch (const std::invalid_argument& e) {
                    std::cerr << "Invalid temperature value at " << timestamp << " for " << countryCodes[i] << std::endl;
                }
                catch (const std::out_of_range& e) {
                    std::cerr << "Temperature value out of range at " << timestamp << " for " << countryCodes[i] << std::endl;
                }
            }
        }
    }

    file.close();
    return data;
}
