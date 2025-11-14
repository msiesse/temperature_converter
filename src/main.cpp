#include <iostream>
#include <string>
#include <exception>
#include <CLI/CLI.hpp>
#include "converter.h"

int main(int argc, char** argv) {
    CLI::App app{"Temperature Converter CLI"};

    // Variables to store parsed arguments
    std::string from;
    std::string to;
    double value = 0.0;

    // Define command line options
    app.add_option("--from", from, "Source temperature unit (C, F, K)")
        ->required();
    app.add_option("--to", to, "Target temperature unit (C, F, K)")
        ->required();
    app.add_option("--value", value, "Temperature value to convert")
        ->required();

    // Parse arguments
    try {
        app.parse(argc, argv);
    } catch (const CLI::ParseError &e) {
        return app.exit(e);
    }

    // Convert temperature
    try {
        double result = convert_temperature(from, to, value);
        std::cout << value << " degrees " << from << " = "
                  << result << " degrees " << to << std::endl;
    } catch (const std::exception &e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
