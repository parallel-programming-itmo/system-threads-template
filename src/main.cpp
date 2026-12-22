#include "monte_carlo.hpp"

#include <chrono>
#include <cstdint>
#include <format>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

static std::int64_t parseInteger(const std::string& token)
{
    std::istringstream input(token);
    input >> std::noskipws;

    std::int64_t value;
    input >> value;

    if (input.fail() || !input.eof()) {
        throw std::invalid_argument("Expected an integer: " + token);
    }

    return value;
}

int main(int argc, char** argv)
{
    if (argc != 2 && argc != 3) {
        std::cerr << "Usage: lab tries [seed]\n";
        return 1;
    }

    try {
        const auto tries = parseInteger(argv[1]);

        if (tries <= 0) {
            throw std::invalid_argument("tries must be positive");
        }

        std::int64_t seed = 0;

        if (argc == 3) {
            seed = parseInteger(argv[2]);

            if (seed < 0) {
                throw std::invalid_argument("seed must be nonnegative");
            }
        }

        std::string radius_token;
        std::string thread_count_token;

        while (std::cin >> radius_token) {
            if (!(std::cin >> thread_count_token)) {
                throw std::invalid_argument("Expected a thread count after the radius");
            }

            const auto radius       = parseInteger(radius_token);
            const auto thread_count = parseInteger(thread_count_token);

            if (radius <= 0 || thread_count <= 0) {
                throw std::invalid_argument("Radius and thread count must be positive");
            }

            const auto start  = std::chrono::steady_clock::now();
            const double area = estimateArea(radius, tries, thread_count, seed);
            const auto finish = std::chrono::steady_clock::now();

            const std::chrono::duration<double, std::milli> elapsed = finish - start;
            std::cout << std::format("{:.3f} {:.3f}\n", elapsed.count(), area);
        }
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
