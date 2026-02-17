#ifndef CONFIG_H
#define CONFIG_H

#include <string>
#include <cstdlib>
#include <iostream>
#include <sstream>

/**
 * @file config.h
 * @brief Environment variable configuration for TrayCer ray tracer
 *
 * This class provides access to environment variable based configuration.
 * All configuration can be set via environment variables or defaults are used.
 */

class Config {
public:
    // Get string value from environment
    static std::string env_string(const char* key, const std::string& default_val = "") {
        const char* val = std::getenv(key);
        if (val == nullptr) {
            return default_val;
        }
        return std::string(val);
    }

    // Get integer value from environment
    static int env_int(const char* key, int default_val = 0) {
        const char* val = std::getenv(key);
        if (val == nullptr) {
            return default_val;
        }
        try {
            return std::stoi(val);
        } catch (const std::exception& e) {
            std::cerr << "Warning: Invalid integer for " << key << ", using default: " << default_val << std::endl;
            return default_val;
        }
    }

    // Get double value from environment
    static double env_double(const char* key, double default_val = 0.0) {
        const char* val = std::getenv(key);
        if (val == nullptr) {
            return default_val;
        }
        try {
            return std::stod(val);
        } catch (const std::exception& e) {
            std::cerr << "Warning: Invalid double for " << key << ", using default: " << default_val << std::endl;
            return default_val;
        }
    }

    // Get boolean value from environment (1, true, TRUE, yes, YES)
    static bool env_bool(const char* key, bool default_val = false) {
        const char* val = std::getenv(key);
        if (val == nullptr) {
            return default_val;
        }
        std::string s(val);
        return (s == "1" || s == "true" || s == "TRUE" || s == "yes" || s == "YES");
    }

    // Parse aspect ratio string (e.g., "16:9" -> 1.777...)
    static double parse_aspect_ratio(const std::string& ratio_str, double default_val = 16.0/9.0) {
        size_t colon_pos = ratio_str.find(':');
        if (colon_pos != std::string::npos) {
            try {
                double width = std::stod(ratio_str.substr(0, colon_pos));
                double height = std::stod(ratio_str.substr(colon_pos + 1));
                return width / height;
            } catch (const std::exception& e) {
                return default_val;
            }
        }
        try {
            return std::stod(ratio_str);
        } catch (const std::exception& e) {
            return default_val;
        }
    }

    // Configuration getters
    static std::string get_default_scene() {
        return env_string("TRAYCER_DEFAULT_SCENE", "scene.json");
    }

    static std::string get_output_dir() {
        return env_string("TRAYCER_OUTPUT_DIR", "outputs");
    }

    static int get_default_image_width() {
        return env_int("TRAYCER_DEFAULT_IMAGE_WIDTH", 256);
    }

    static double get_default_aspect_ratio() {
        std::string ratio_str = env_string("TRAYCER_DEFAULT_ASPECT_RATIO", "16:9");
        return parse_aspect_ratio(ratio_str, 16.0/9.0);
    }

    static int get_default_samples() {
        return env_int("TRAYCER_DEFAULT_SAMPLES", 100);
    }

    static int get_default_max_depth() {
        return env_int("TRAYCER_DEFAULT_MAX_DEPTH", 50);
    }

    static double get_default_gamma() {
        return env_double("TRAYCER_DEFAULT_GAMMA", 0.5);
    }

    static bool is_verbose() {
        return env_bool("TRAYCER_VERBOSE", true);
    }

    static int get_num_threads() {
        return env_int("TRAYCER_NUM_THREADS", 0);  // 0 = auto-detect
    }

    static bool is_debug() {
        return env_bool("TRAYCER_DEBUG", false);
    }

    // Print current configuration
    static void print_config() {
        if (is_verbose()) {
            std::cout << "TrayCer Configuration:" << std::endl;
            std::cout << "  Default Scene: " << get_default_scene() << std::endl;
            std::cout << "  Output Directory: " << get_output_dir() << std::endl;
            std::cout << "  Default Image Width: " << get_default_image_width() << std::endl;
            std::cout << "  Default Aspect Ratio: " << get_default_aspect_ratio() << std::endl;
            std::cout << "  Default Samples: " << get_default_samples() << std::endl;
            std::cout << "  Default Max Depth: " << get_default_max_depth() << std::endl;
            std::cout << "  Default Gamma: " << get_default_gamma() << std::endl;
            std::cout << "  Verbose: " << (is_verbose() ? "true" : "false") << std::endl;
            std::cout << "  Threads: " << (get_num_threads() == 0 ? "auto" : std::to_string(get_num_threads())) << std::endl;
            std::cout << "  Debug: " << (is_debug() ? "true" : "false") << std::endl;
            std::cout << std::endl;
        }
    }
};

#endif // CONFIG_H