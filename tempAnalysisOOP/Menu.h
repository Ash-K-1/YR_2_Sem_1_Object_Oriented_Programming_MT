#pragma once

#include <string>

class Menu {
public:
    void display();

private:
    void printHelp();
    void printCountryTempData();
    void printCountryTempPlot();
    void printCountryTempDataAndPlot();
    void generateReport();
};

