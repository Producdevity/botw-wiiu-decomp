#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02e6bf5c(void*, unsigned);

extern "C" void fn_03008534(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" int data_1023f030;

extern "C" int data_1023f040;

extern "C" int data_1023f058;

namespace {
struct TripleVtableDestroyTarget {
    char unknown_0[0x10];
    void* vtable_10;
    char unknown_14[0x90];
    void* vtable_A4;
    void* vtable_A8;
};
} // namespace

extern "C" void fn_02fa7f04(void* object, int flags) {
    if (object != 0) {
        static_cast<TripleVtableDestroyTarget*>(object)->vtable_10 = &data_1023f030;
        static_cast<TripleVtableDestroyTarget*>(object)->vtable_A8 = &data_1023f040;
        static_cast<TripleVtableDestroyTarget*>(object)->vtable_A4 = &data_1023f058;
        fn_02e6bf5c((char*)object + 0x1B90, 2U);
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

extern "C" Holder data_105416e8;

extern "C" int fn_02fa8704() {
    ((Action)data_105416e8.vtable[7])(&data_105416e8);
    return data_105416e8.value;
}

extern "C" bool fn_02fa9348(void* p) { return false; }

extern "C" unsigned int fn_02fa9484(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_02fa948c(const void* owner, unsigned int index) {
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

extern "C" const void* fn_02fa94dc(const void* owner, unsigned int index) {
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

extern "C" const float data_1023e9c8;

extern "C" float fn_02fa94fc(void* p) { return data_1023e9c8; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104920d0, data_104920d4, data_1023e860, Pointer,
                            data_10486708, data_10486fec, data_1023e850, Pointer, data_10486700,
                            data_10486f80, data_1023e840, Token, data_104866fc, data_10486f7c,
                            data_1023e830, Token, data_104866f8, data_10486f78, data_1023e7f0);

extern "C" bool fn_02fa9c1c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
