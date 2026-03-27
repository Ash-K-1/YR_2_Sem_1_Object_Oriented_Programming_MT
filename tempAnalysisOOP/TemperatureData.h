#pragma once

#include <string>
#include <vector>
#include <map>

/** Learnt and implemented code from coursera*/
class TemperatureData {
public:
    void loadFromCSV(const std::string& filename);
    void printData(const std::string& countryCode, const std::string& startDate, const std::string& endDate);
    void plotData(const std::string& countryCode, const std::string& startDate, const std::string& endDate);

/** Written by myself by using map function and code learnt from coursera */
private:
    std::map<std::string, std::map<std::string, std::vector<double>>> data;

    std::vector<double> getTemperatureData(const std::string& countryCode, const std::string& startDate, const std::string& endDate);
    std::map<std::string, std::vector<double>> getYearlyTemperatureData(const std::string& countryCode, const std::string& startDate, const std::string& endDate);
    std::string getYear(const std::string& timestamp);
    void calculateStatistics(const std::vector<double>& temperatures, double& open, double& close, double& high, double& low, double previousAverage);
    void plot(const std::map<std::string, double>& yearlyAverages);  
};



