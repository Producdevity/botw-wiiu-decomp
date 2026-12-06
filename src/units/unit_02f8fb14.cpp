#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

namespace {
struct Component {
    char unknown_0[0x10];
    int* table_10;
    char unknown_14[0x90];
    int* table_a4;
    int* table_a8;
    char unknown_ac[0x1AE8];
    char member[1];
};
} // namespace

extern "C" void fn_02e6bf5c(void*, unsigned);

extern "C" void fn_03008534(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" int data_10237c90;

extern "C" int data_10237ca0;

extern "C" int data_10237cb8;

extern "C" void fn_02f8edb4(void* object, int flags) {
    if (object != 0) {
        ((Component*)object)->table_10 = &data_10237c90;
        ((Component*)object)->table_a8 = &data_10237ca0;
        ((Component*)object)->table_a4 = &data_10237cb8;
        fn_02e6bf5c(((Component*)object)->member, 2U);
        fn_03008534(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

struct Holder {
    int value;
    void* const* vtable;
};

typedef void (*Action)(Holder*);

extern "C" Holder data_10540030;

extern "C" int fn_02f8f6a8() {
    ((Action)data_10540030.vtable[7])(&data_10540030);
    return data_10540030.value;
}

extern "C" bool fn_02f903a4(void* p) { return false; }

extern "C" unsigned int fn_02f904e0(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_02f904e8(const void* owner, unsigned int index) {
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

extern "C" const void* fn_02f90538(const void* owner, unsigned int index) {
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

extern "C" const float data_102375e0;

extern "C" float fn_02f90558(void* p) { return data_102375e0; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048676c, data_10492058, data_10237478, Pointer,
                            data_10486708, data_10486fec, data_10237468, Pointer, data_10486700,
                            data_10486f80, data_10237458, Token, data_104866fc, data_10486f7c,
                            data_10237448, Token, data_104866f8, data_10486f78, data_10237408);

extern "C" bool fn_02f90c78(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
