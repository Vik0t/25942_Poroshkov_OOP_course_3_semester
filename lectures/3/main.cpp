#include "config.hpp"
#include <filesystem>
#include <iostream>

int main(int argc, char** argv) {
    try {
        Config config;
        if (argc == 2 && std::string(argv[1]) == "-h") {
            config.help(std::cout);
            return 0;
        }
        if (argc < 5 || std::string(argv[1]) != "-c") throw ArgumentsError();
        Args paths(argv + 4, argv + argc);
        std::string output = argv[3];
        if (std::filesystem::exists(output)) {
            if (std::filesystem::exists(argv[2]) && std::filesystem::equivalent(output, argv[2])) throw ArgumentsError();
            for (const std::string& path : paths) {
                if (std::filesystem::exists(path) && std::filesystem::equivalent(output, path)) throw ArgumentsError();
            }
        }
        for (std::size_t i = 1; i < paths.size(); ++i) {
            WavInput check(paths[i]);
        }
        std::unique_ptr<WavInput> first = std::make_unique<WavInput>(paths[0]);
        std::uint32_t count = first->size();
        Source result = config.load(argv[2], std::move(first), paths);
        WavOutput file(output, count);
        file.save(*result);
    } catch (const Error& error) {
        std::cerr << error.what() << '\n';
        return error.code;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 5;
    }
}
