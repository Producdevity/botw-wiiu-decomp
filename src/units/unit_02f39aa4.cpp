#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" int fn_02f38d44(void* p) { return 8192; }

extern "C" void fn_02e6bf5c(void*, unsigned);

extern "C" void fn_03008534(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" int data_1022b1c0;

extern "C" int data_1022b1d0;

extern "C" int data_1022b1e8;

namespace {
struct TripleVtableDestroyTarget {
    char unknown_0[0x10];
    void* vtable_10;
    char unknown_14[0x90];
    void* vtable_A4;
    void* vtable_A8;
};
} // namespace

extern "C" void fn_02f38f3c(void* self, int flags) {
    if (self != 0) {
        *(void**)((char*)self + 0x10) = &data_1022b1c0;
        *(void**)((char*)self + 0xA8) = &data_1022b1d0;
        *(void**)((char*)self + 0xA4) = &data_1022b1e8;
        fn_02e6bf5c((char*)self + 0x1B90, 2U);
        fn_03008534(self, 0U);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

struct Holder {
    int value;
    void* const* vtable;
};

typedef void (*Action)(Holder*);

extern "C" Holder data_10531270;

extern "C" int fn_02f396f0() {
    ((Action)data_10531270.vtable[7])(&data_10531270);
    return data_10531270.value;
}

extern "C" bool fn_02f3a334(void* p) { return false; }

extern "C" unsigned int fn_02f3a470(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_02f3a478(const void* owner, unsigned int index) {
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

extern "C" const void* fn_02f3a4c8(const void* owner, unsigned int index) {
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

extern "C" const float data_1022ab88;

extern "C" float fn_02f3a4e8(void* p) { return data_1022ab88; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10491fec, data_10491ff0, data_1022aa20, Pointer,
                            data_10486708, data_10486fec, data_1022aa10, Pointer, data_10486700,
                            data_10486f80, data_1022aa00, Token, data_104866fc, data_10486f7c,
                            data_1022a9f0, Token, data_104866f8, data_10486f78, data_1022a9b0);

extern "C" bool fn_02f3ac08(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
