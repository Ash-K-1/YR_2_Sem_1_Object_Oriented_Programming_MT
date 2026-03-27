# Object-Oriented Programming — Mid-Term (Temperature Analysis Tool)

**Module:** CM2005 Object-Oriented Programming
**Year:** 2 · Semester 1
**Assessment:** Mid-Term Assignment
**Programme:** BSc Computer Science — University of London

---

## Overview

A **C++ command-line application** that reads temperature data from a CSV file and provides a menu-driven interface for analysis and report generation. The project demonstrates core OOP principles including encapsulation, separation of concerns, and modular class design.

---

## Features

- CSV file parsing for temperature datasets
- Interactive text-based menu for navigating analysis options
- Statistical analysis on temperature records
- Report generation from parsed data
- Clean class-based architecture with header/source separation

---

## Repository Structure

```
tempAnalysisOOP/
├── tempAnalysis.cpp       # Application entry point
├── CSVParser.cpp / .h     # CSV file reading and parsing
├── TemperatureData.cpp / .h # Data model for temperature records
├── Menu.cpp / .h          # Interactive CLI menu system
├── ReportGenerator.cpp / .h # Analysis and report output
├── temp.csv               # Sample temperature dataset
└── menu                   # Compiled binary (Linux/macOS)
```

---

## Tech Stack

- **Language:** C++
- **Paradigm:** Object-Oriented Programming
- **Build:** G++ / clang++

---

## How to Build & Run

```bash
g++ -o tempAnalysis tempAnalysis.cpp CSVParser.cpp TemperatureData.cpp Menu.cpp ReportGenerator.cpp
./tempAnalysis
```

---

## Additional Files

| File | Description |
|------|-------------|
| `OOP_Report.pdf` | Written report documenting design and implementation |
