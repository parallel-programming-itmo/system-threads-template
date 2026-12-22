#pragma once

#include <cstddef>
#include <cstdint>

double estimateArea(double radius, std::uint64_t tries, std::size_t thread_count, std::uint64_t seed);
