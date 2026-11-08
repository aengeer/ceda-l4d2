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

    ESendPropType m_type;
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
    CRecvProp* m_pProps;
    int m_nProps;
    int m_count;
    void* m_decoder;
    char* m_name;
    bool m_isInitialized;
    bool m_inMainList;
};

class CRecvProp {
public:
    const char* m_pVarName;
    ESendPropType m_RecvType;
    int m_Flags;
    int m_StringBufferSize;
    bool m_bInsideArray;
    const void* m_pExtraData;
    CRecvProp* m_pArrayProp;
    void* m_ArrayLengthProxy;
    void* m_ProxyFn;
    void* m_DataTableProxyFn;
    CRecvTable* m_pDataTable;
    int m_Offset;
    int m_ElementStride;
    int m_nElements;
    const char* m_pParentArrayPropName;
};