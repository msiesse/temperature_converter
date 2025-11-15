#include "converter.h"
#include <stdexcept>
#include <algorithm>
#include <cctype>
#include <_ctype.h>

// Helper function to convert string to uppercase
std::string to_upper(std::string str) {
    std::transform(str.begin(), str.end(), str.begin(),
                   std::toupper);
    return str;
}

// Convert any temperature to Celsius first
double to_celsius(const std::string& from, double value) {
    std::string unit = to_upper(from);

    if (unit == "C" || unit == "CELSIUS") {
        return value;
    } else if (unit == "F" || unit == "FAHRENHEIT") {
        return (value - 32.0) * 5.0 / 9.0;
    } else if (unit == "K" || unit == "KELVIN") {
        return value - 273.15;
    } else {
        throw std::invalid_argument("Unknown temperature unit: " + from);
    }
}

// Convert from Celsius to target unit
double from_celsius(const std::string& to, double celsius) {
    std::string unit = to_upper(to);

    if (unit == "C" || unit == "CELSIUS") {
        return celsius;
    } else if (unit == "F" || unit == "FAHRENHEIT") {
        return (celsius * 9.0 / 5.0) + 32.0;
    } else if (unit == "K" || unit == "KELVIN") {
        return celsius + 273.15;
    } else {
        throw std::invalid_argument("Unknown temperature unit: " + to);
    }
}

// Main conversion function
double convert_temperature(const std::string& from, const std::string& to, double value) {
    // Convert to Celsius first, then to target unit
    double celsius = to_celsius(from, value);
    return from_celsius(to, celsius);
}
