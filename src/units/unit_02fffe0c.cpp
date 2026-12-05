#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

struct Holder {
    int value;
    void* const* vtable;
};

typedef void (*Action)(Holder*);

extern "C" Holder data_10544724;

extern "C" int fn_02fff934() {
    ((Action)data_10544724.vtable[7])(&data_10544724);
    return data_10544724.value;
}

extern "C" bool fn_0300073c(void* p) { return false; }

extern "C" unsigned int fn_03000878(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_03000880(const void* owner, unsigned int index) {
    const bounded_record_lookup::RecordTables* tables =
        static_cast<const bounded_record_lookup::RecordTables*>(owner);
    typedef bounded_record_lookup::KeyRecord KeyRecord;
    const bounded_record_lookup::RecordArray<KeyRecord>& array = tables->keys;
    unsigned int offset = array.count;
    unsigned long records = reinterpret_cast<unsigned long>(array.records);
    if (index < offset) {
        offset = index * sizeof(KeyRecord);
        records += offset;
    }
    return reinterpret_cast<const KeyRecord*>(records)->key;
}

extern "C" const void* fn_030008d0(const void* owner, unsigned int index) {
    const bounded_record_lookup::RecordTables* tables =
        static_cast<const bounded_record_lookup::RecordTables*>(owner);
    typedef bounded_record_lookup::ValueRecord ValueRecord;
    const bounded_record_lookup::RecordArray<ValueRecord>& array = tables->values;
    unsigned int offset = array.count;
    unsigned long records = reinterpret_cast<unsigned long>(array.records);
    if (index < offset) {
        offset = index * sizeof(ValueRecord);
        records += offset;
    }
    return reinterpret_cast<const ValueRecord*>(records)->value;
}

extern "C" const float data_1024d124;

extern "C" float fn_030008f0(void* p) { return data_1024d124; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10492150, data_10492154, data_1024cfbc, Pointer,
                            data_10486708, data_10486fec, data_1024cfac, Pointer, data_10486700,
                            data_10486f80, data_1024cf9c, Token, data_104866fc, data_10486f7c,
                            data_1024cf8c, Token, data_104866f8, data_10486f78, data_1024cf4c);

extern "C" bool fn_03001010(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
