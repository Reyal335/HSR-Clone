#include <random>
#include <string>
#include <string_view>
#include "random_id.hpp"

std::string generate_short_id(size_t length) {
    constexpr std::string_view chars = "ABCDEFGHJKLMNPQRSTUVWXYZ23456789";

    thread_local std::random_device rd;
    thread_local std::mt19937 gen(rd());
    std::uniform_int_distribution<size_t> dis (0, chars.size() - 1);

    std::string id;
    id.reserve(length);
    for (size_t i = 0; i < length; ++i) {
        id += chars[dis(gen)];
    }
    return id;
}