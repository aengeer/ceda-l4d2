#pragma once

#include <unordered_map>
extern class CRecvTable;

#define NETVAR(name, var, ...)

namespace netvar {

    void setup();

    void dump();

    std::unordered_map<int, int> data = {};
}