#pragma once
#include <cmath>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

inline std::string readText(const char* prompt) {
    for (;;) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) throw std::runtime_error("Input ended");
        if (line.find_first_not_of(" \t") != std::string::npos) return line;
        std::cout << "Enter a nonempty value.\n";
    }
}

template<class T>
T readNumber(const char* prompt, T low, T high) {
    for (;;) {
        std::istringstream input(readText(prompt));
        try {
            T value; char extra;
            if (!(input >> value) || (input >> extra)) throw std::invalid_argument("Expected a number");
            if (!std::isfinite(static_cast<double>(value)) || value < low || value > high)
                throw std::out_of_range("Value outside the allowed range");
            return value;
        } catch (const std::exception& error) {
            std::cout << error.what() << " (" << low << " to " << high << "). Try again.\n";
        }
    }
}
