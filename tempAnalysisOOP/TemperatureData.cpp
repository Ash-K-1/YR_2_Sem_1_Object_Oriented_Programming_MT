#include "TemperatureData.h"
#include "CSVParser.h"
#include <iostream>
#include <algorithm>
#include <limits>
#include <iomanip>
#include <numeric>

/** Written by myself */

void TemperatureData::loadFromCSV(const std::string& filename) {
    CSVParser parser;
    data = parser.parse(filename);
}

void TemperatureData::printData(const std::string& countryCode, const std::string& startDate, const std::string& endDate) {
    auto yearlyData = getYearlyTemperatureData(countryCode, startDate, endDate);

    if (yearlyData.empty()) {
        std::cout << "No data available for the specified range.\n";
        return;
    }

    std::cout << std::setw(10) << "Year" << " | "
              << std::setw(10) << "Open" << " | "
              << std::setw(10) << "High" << " | "
              << std::setw(10) << "Low" << " | "
              << std::setw(10) << "Close" << std::endl;
    std::cout << "----------------------------------------------------------" << std::endl;

    double previousAverage = 0;

    for (const auto& entry : yearlyData) {
        double open, close, high, low;
        calculateStatistics(entry.second, open, close, high, low, previousAverage);

        std::cout << std::setw(10) << entry.first << " | "
                  << std::setw(10) << open << " | "
                  << std::setw(10) << high << " | "
                  << std::setw(10) << low << " | "
                  << std::setw(10) << close << std::endl;

        previousAverage = close;
    }
}

void TemperatureData::plotData(const std::string& countryCode, const std::string& startDate, const std::string& endDate) {
    auto yearlyData = getYearlyTemperatureData(countryCode, startDate, endDate);
    if (yearlyData.empty()) {
        std::cout << "No data available for the specified range.\n";
        return;
    }

    std::map<std::string, double> yearlyAverages;
    for (const auto& entry : yearlyData) {
        double average = std::accumulate(entry.second.begin(), entry.second.end(), 0.0) / entry.second.size();
        yearlyAverages[entry.first] = average;
    }

    plot(yearlyAverages);
}

std::vector<double> TemperatureData::getTemperatureData(const std::string& countryCode, const std::string& startDate, const std::string& endDate) {
    std::vector<double> temperatures;
    auto it = data.find(countryCode);
    if (it != data.end()) {
        for (const auto& entry : it->second) {
            if (entry.first >= startDate && entry.first <= endDate) {
                temperatures.insert(temperatures.end(), entry.second.begin(), entry.second.end());
            }
        }
    }
    return temperatures;
}

std::map<std::string, std::vector<double>> TemperatureData::getYearlyTemperatureData(const std::string& countryCode, const std::string& startDate, const std::string& endDate) {
    std::map<std::string, std::vector<double>> yearlyData;
    auto it = data.find(countryCode);
    if (it != data.end()) {
        for (const auto& entry : it->second) {
            std::string year = getYear(entry.first);
            if (year >= startDate.substr(0, 4) && year <= endDate.substr(0, 4)) {
                yearlyData[year].insert(yearlyData[year].end(), entry.second.begin(), entry.second.end());
            }
        }
    }
    return yearlyData;
}

std::string TemperatureData::getYear(const std::string& timestamp) {
    return timestamp.substr(0, 4);
}

void TemperatureData::calculateStatistics(const std::vector<double>& temperatures, double& open, double& close, double& high, double& low, double previousAverage) {
    if (temperatures.empty()) return;

    open = previousAverage;
    close = std::accumulate(temperatures.begin(), temperatures.end(), 0.0) / temperatures.size();
    high = *std::max_element(temperatures.begin(), temperatures.end());
    low = *std::min_element(temperatures.begin(), temperatures.end());
}

void TemperatureData::plot(const std::map<std::string, double>& yearlyAverages) {
    if (yearlyAverages.empty()) return;

    double minTemp = std::numeric_limits<double>::max();
    double maxTemp = std::numeric_limits<double>::lowest();

    for (const auto& entry : yearlyAverages) {
        if (entry.second < minTemp) minTemp = entry.second;
        if (entry.second > maxTemp) maxTemp = entry.second;
    }

    int plotHeight = 20;
    int plotWidth = yearlyAverages.size();
    double range = maxTemp - minTemp;

    // Print y-axis labels and data points
    for (int i = plotHeight; i >= 0; --i) {
        double threshold = minTemp + (range * i / plotHeight);
        std::cout << std::setw(4) << std::fixed << std::setprecision(2) << threshold << " | ";
        for (const auto& entry : yearlyAverages) {
            if (entry.second >= threshold) {
                std::cout << std::setw(5) << "*";
            } else {
                std::cout << std::setw(5) << " ";
            }
        }
        std::cout << "\n";
    }

    // Print x-axis labels
    std::cout << "       ";
    for (const auto& entry : yearlyAverages) {
        std::cout << std::setw(5) << entry.first.substr(2, 2);
    }
    std::cout << "\n";
}


