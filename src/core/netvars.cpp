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
    for (auto i = 0; i < table->m_nProps; ++i) {
        const CRecvProp* prop = &table->m_pProps[i];

        if (!prop || !prop->m_pVarName)
            continue;

        if (isdigit(prop->m_pVarName[0]))
            continue;

        if (hash::runTime(prop->m_pVarName) == hash::compileTime("baseclass"))
            continue;

        if (prop->m_RecvType == ESendPropType::DATATABLE && prop->m_pDataTable) {
            netvars::dump(base, prop->m_pDataTable, offset + prop->m_Offset);
        }

        auto name = std::format("{}->{}", base, prop->m_pVarName);
        netvars::data[hash::runTime(name.c_str())] = offset + prop->m_Offset;

        // std::clog << name << " = 0x" << std::hex << (offset + prop->m_Offset) << std::endl;
    }
}
