#pragma once

#include <string>
#include <map>
#include <vector>

class CSVParser {
public:
    std::map<std::string, std::map<std::string, std::vector<double>>> parse(const std::string& filename);  //std::map is used to efficiently store and retrieve data based on key
};
