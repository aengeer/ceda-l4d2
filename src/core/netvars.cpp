#include "../util/hash.hpp"

#include "netvars.hpp"
#include "interfaces.hpp"

class CClientClass;

void netvars::setup() {
    for (CClientClass* client = interfaces::client->GetAllClasses(); client; client = client->next)
        if (CRecvTable* table = client->table)
            netvars::dump(client->networkName, table, 0);
}

void netvars::dump(const std::string_view base, CRecvTable* table, const unsigned int offset) {
    for (auto i = 0; i < table->count; ++i) {
        const CRecvProp* prop = &table->props[i];

        if (!prop)
            continue;

        if (isdigit(prop->name[0]))
            continue;

        if (hash::runTime(prop->name) == hash::compileTime("baseclass"))
            continue;

        if (prop->type == ESendPropType::DATATABLE && prop->table && prop->table->name[0] == 'D')
            netvars::dump(base, prop->table, offset + prop->offset);

        netvars::data[hash::runTime(std::format("{}->{}", base, prop->name).c_str())] = offset + prop->offset;
    }
}
