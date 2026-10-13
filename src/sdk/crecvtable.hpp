#pragma once

#include <basetsd.h>
enum class ESendPropType : int {
    INT = 0,
    FLOAT,
    VECTOR,
    VECTOR2D,
    STRING,
    ARRAY,
    DATATABLE,
    INT64,
    SENDPROPTYPEMAX
};

class CDataVariant {
    union {
        float Float;
        int Int;
        char* String;
        void* Data;
        float Vector[3];
        INT64 Int64;
    };

    ESendPropType type;
};

class CRecvProp;
class CRecvProxyData {
public:
    CRecvProp* prop;
    CDataVariant value;
    int element;
    int objectID;
};

class CRecvTable {
public:
    CRecvProp* props;
    int count;
    void* decoder;
    char* name;
    bool isInitialized;
    bool inMainList;
};

class CRecvProp {
public:
    char* name;
    ESendPropType type;
    int flags;
    int stringBufferSize;
    bool isInsideArray;
    const void* extraData;
    CRecvProp* prop;
    void* arrayLengthProxyFn;
    void* proxyFn;
    void* dataTableProxyFn;
    CRecvTable* table;
    unsigned int offset;
    int stride;
    int elements;
    const char* parentPropName;
};