#ifndef CONVERTER_H
#define CONVERTER_H

#include <string>

// Convert temperature from one unit to another
// Returns the converted value
double convert_temperature(const std::string& from, const std::string& to, double value);

#endif // CONVERTER_H
