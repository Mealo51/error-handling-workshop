#include "bad_config_loader.hpp"
#include <string>
#include <fstream>
#include <iostream>

// NOTE FOR STUDENTS: This file is intentionally poor. Your task is to redesign
// the error handling API and implementation of the config loader to make it robust, 
// easy to use and idiomatic.


// Very naive, intentionally poor implementation.
// - Uses a global Config.
// - Returns only bool, no info about the error.
// - Logs to std::cerr inside the loader.
// - Mixes loading, validation, defaults, and logging.
// - Minor nits: takes string, should prefer std::string_view
//      or even std::filesystem::path
Config load_config(const std::string& path)
{
    Config config{ 800, 600, "Default Title" };

    std::ifstream in(path);
    if (!in) {
		throw ConfigLoadException(ConfigError::CannotOpen, "Failed to open config file: " + path);
    }

    int width = 0;
    int height = 0;
    std::string title;

    // Try to read width and height.
    // We do almost no error checking here on purpose.
    in >> width;
    in >> height;
    std::cout << width << " " << height << " " << title << std::endl;
    if (!in) {
		throw ConfigLoadException(ConfigError::ParseError, "Failed to read width/height from config file: " + path);
    }

    // Consume the end of line and then read the title line.
    std::getline(in, title);         // consume rest of line after height
    std::getline(in, title);         // actual title line
    std::cout << width << " " << height << " " << title << std::endl;
    if (!in) {
		throw(ConfigLoadException(ConfigError::ParseError, "Failed to read title from config file: " + path));
    }

    // Minimal validation (also intentionally weak).
    if (width <= 0 || height <= 0) {
		throw(ConfigLoadException(ConfigError::InvalidValue, "Invalid resolution in config file: " + std::to_string(width) + "x" + std::to_string(height)));

    }

    if (title.empty()) {
		throw(ConfigLoadException(ConfigError::MissingField, "Missing title in config file: " + path));
    }

    config.width = width;
    config.height = height;
    config.title = title;
    std::cout<<width<<" " << height << " " << title << std::endl;
    return config;
}