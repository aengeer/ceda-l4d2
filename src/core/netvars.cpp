#include "netvars.hpp"
#include "interfaces.hpp"

extern class CClientClass;

void netvar::setup() {
    for (CClientClass* client = interfaces::client->GetAllClasses(); client; client->next) {
        if (CRecvTable* table = client->table) {
            dump(client->networkName, table, 0);
        }
    }
}