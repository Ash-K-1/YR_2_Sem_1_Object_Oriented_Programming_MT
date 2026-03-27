#include "Menu.h"
#include "TemperatureData.h"
#include "ReportGenerator.h"
#include <iostream>

/** Implemented code learnt from coursera*/

void Menu::display() {
    int choice;
    std::string countryCode, startDate, endDate;

    while (true) {
        std::cout << "1. Print Help\n";
        std::cout << "2. Print country temp data\n";
        std::cout << "3. Print country temp plot\n";
        std::cout << "4. Print country temp data and plot\n";
        std::cout << "5. Exit\n";
        std::cout << "Choose 1-5: ";
        std::cin >> choice;

        /** Written by me */

        switch (choice) {
        case 1:
            printHelp();
            break;
        case 2:
            printCountryTempData();
            break;
        case 3:
            printCountryTempPlot();
            break;
        case 4:
            printCountryTempDataAndPlot();
            break;
        case 5:
            generateReport();
            return;
        default:
            std::cout << "Invalid choice. Please try again.\n";
            break;
        }
    }
}

void Menu::printHelp() {
    std::cout << "Help Information:\n";
    std::cout << "1. Print Help: Displays this help information.\n";
    std::cout << "2. Print country temp data: Displays temperature data for a specified country and date range.\n";
    std::cout << "3. Print country temp plot: Plots temperature data for a specified country and date range.\n";
    std::cout << "4. Print country temp data and plot: Displays and plots temperature data for a specified country and date range.\n";
    std::cout << "5. Exit: Exits the program.\n";
}

void Menu::printCountryTempData() {
    std::string countryCode, startDate, endDate;
    std::cout << "Enter Country Code (e.g., AT, GB): ";
    std::cin >> countryCode;
    std::cout << "Enter Start Date (YYYYMMDD): ";
    std::cin >> startDate;
    std::cout << "Enter End Date (YYYYMMDD): ";
    std::cin >> endDate;

    TemperatureData tempData;
    tempData.loadFromCSV("temp.csv");
    tempData.printData(countryCode, startDate, endDate);
}

void Menu::printCountryTempPlot() {
    std::string countryCode, startDate, endDate;
    std::cout << "Enter Country Code (e.g., AT, GB): ";
    std::cin >> countryCode;
    std::cout << "Enter Start Date (YYYYMMDD): ";
    std::cin >> startDate;
    std::cout << "Enter End Date (YYYYMMDD): ";
    std::cin >> endDate;

    TemperatureData tempData;
    tempData.loadFromCSV("temp.csv");
    tempData.plotData(countryCode, startDate, endDate);
}

void Menu::printCountryTempDataAndPlot() {
    std::string countryCode, startDate, endDate;
    std::cout << "Enter Country Code (e.g., AT, GB): ";
    std::cin >> countryCode;
    std::cout << "Enter Start Date (YYYYMMDD): ";
    std::cin >> startDate;
    std::cout << "Enter End Date (YYYYMMDD): ";
    std::cin >> endDate;

    TemperatureData tempData;
    tempData.loadFromCSV("temp.csv");
    tempData.printData(countryCode, startDate, endDate);
    tempData.plotData(countryCode, startDate, endDate);
}

void Menu::generateReport() {
    ReportGenerator reportGen;
    reportGen.generate();
}
