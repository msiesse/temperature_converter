#include <gtest/gtest.h>
#include "converter.h"

// Test Celsius to Fahrenheit conversion
TEST(TemperatureConverterTest, CelsiusToFahrenheit) {
    EXPECT_DOUBLE_EQ(convert_temperature("C", "F", 0), 32.0);
    EXPECT_DOUBLE_EQ(convert_temperature("C", "F", 100), 212.0);
    EXPECT_DOUBLE_EQ(convert_temperature("C", "F", -40), -40.0);
}

// Test Fahrenheit to Celsius conversion
TEST(TemperatureConverterTest, FahrenheitToCelsius) {
    EXPECT_DOUBLE_EQ(convert_temperature("F", "C", 32), 0.0);
    EXPECT_DOUBLE_EQ(convert_temperature("F", "C", 212), 100.0);
    EXPECT_DOUBLE_EQ(convert_temperature("F", "C", -40), -40.0);
}

// Test Celsius to Kelvin conversion
TEST(TemperatureConverterTest, CelsiusToKelvin) {
    EXPECT_DOUBLE_EQ(convert_temperature("C", "K", 0), 273.15);
    EXPECT_DOUBLE_EQ(convert_temperature("C", "K", -273.15), 0.0);
}

// Test Kelvin to Celsius conversion
TEST(TemperatureConverterTest, KelvinToCelsius) {
    EXPECT_DOUBLE_EQ(convert_temperature("K", "C", 273.15), 0.0);
    EXPECT_DOUBLE_EQ(convert_temperature("K", "C", 373.15), 100.0);
}

// Test case insensitivity
TEST(TemperatureConverterTest, CaseInsensitive) {
    EXPECT_DOUBLE_EQ(convert_temperature("celsius", "fahrenheit", 0), 32.0);
    EXPECT_DOUBLE_EQ(convert_temperature("CELSIUS", "FAHRENHEIT", 100), 212.0);
}

// Test same unit conversion (identity)
TEST(TemperatureConverterTest, SameUnitConversion) {
    EXPECT_DOUBLE_EQ(convert_temperature("C", "C", 25), 25.0);
    EXPECT_DOUBLE_EQ(convert_temperature("F", "F", 77), 77.0);
    EXPECT_DOUBLE_EQ(convert_temperature("K", "K", 300), 300.0);
}

// Test invalid unit handling
TEST(TemperatureConverterTest, InvalidUnitThrows) {
    EXPECT_THROW(convert_temperature("X", "C", 100), std::invalid_argument);
    EXPECT_THROW(convert_temperature("C", "Y", 100), std::invalid_argument);
}
