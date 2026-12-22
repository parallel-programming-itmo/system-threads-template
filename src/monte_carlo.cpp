#include "monte_carlo.hpp"

#include <future>
#include <random>
#include <vector>

static std::uint64_t countHits(std::uint64_t tries, std::uint64_t seed)
{
    std::mt19937_64 generator(seed);
    std::uniform_real_distribution<double> coordinate(0.0, 1.0);

    std::uint64_t hits = 0;

    for (std::uint64_t i = 0; i < tries; ++i) {
        const double x = coordinate(generator);
        const double y = coordinate(generator);

        if (x * x + y * y <= 1.0) {
            ++hits;
        }
    }

    return hits;
}

double estimateArea(double radius, std::uint64_t tries, std::size_t thread_count, std::uint64_t seed)
{
    std::vector<std::future<std::uint64_t>> results;
    results.reserve(thread_count);

    const auto per_thread = tries / thread_count;
    const auto remainder  = tries % thread_count;

    for (std::size_t i = 0; i < thread_count; ++i) {
        auto count = per_thread;

        if (i < remainder) {
            ++count;
        }

        results.push_back(std::async(std::launch::async, countHits, count, seed + i));
    }

    std::uint64_t total_hits = 0;

    for (auto& result : results) {
        total_hits += result.get();
    }

    constexpr double quadrants_per_circle = 4.0;
    const double pi_estimate              = quadrants_per_circle * total_hits / tries;
    return pi_estimate * radius * radius;
}
