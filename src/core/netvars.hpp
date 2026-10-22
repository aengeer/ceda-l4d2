#pragma once

#include "../context.hpp"

extern class CClientClass;
extern class CRecvTable;

#define NETVAR(name, var, ...)                                                            \
    inline std::add_lvalue_reference_t<__VA_ARGS__> name() {                              \
        static const uint32_t offset = netvars::data[hash::CompileTime(var)];             \
        return *reinterpret_cast<std::add_pointer_t<__VA_ARGS>>(uint32_t(this) + offset); \
    }

namespace netvar {

    void setup();

    void dump(CClientClass* client, CRecvTable* table, ...);

    std::unordered_map<int, int> data = {};
}