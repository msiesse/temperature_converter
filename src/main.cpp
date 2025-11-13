#include <iostream>
#include <string>
#include <CLI/CLI.hpp>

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

    // Display parsed values
    std::cout << "Converting " << value << " degrees " << from
              << " to " << to << std::endl;

    return 0;
}
