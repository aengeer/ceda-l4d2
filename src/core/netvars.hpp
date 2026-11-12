#pragma once

#include "../context.hpp"
#include "../util/hash.hpp"

class CRecvTable;

#define NETVAR(name, var, ...)                                                               \
    inline std::add_lvalue_reference_t<__VA_ARGS__> name() {                                 \
        static const uintptr_t offset = netvars::data[hash::compileTime(var)];               \
        return *reinterpret_cast<std::add_pointer_t<__VA_ARGS__>>(uintptr_t(this) + offset); \
    }

namespace netvars {

    void setup();

    void dump(const std::string_view base, CRecvTable* table, const unsigned int offset = 0);

    inline std::unordered_map<unsigned int, unsigned int> data = {};
}  // namespace netvars