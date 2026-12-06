#include "botw/runtime_type_chain.h"
#include "botw/bounded_record_lookup.h"

typedef int s32;

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_03605650(void*, unsigned);

extern "C" void fn_03a3c398(void*, unsigned);

extern "C" s32 data_102f5620;

extern "C" s32 data_102f5630;

extern "C" s32 data_102f5648;

namespace {
struct TripleVtableDestroyTarget {
    char unknown_0[0x10];
    void* vtable_10;
    char unknown_14[0x90];
    void* vtable_A4;
    void* vtable_A8;
};
} // namespace

extern "C" void fn_035f2f3c(void* object, s32 flags) {
    if (object != 0) {
        static_cast<TripleVtableDestroyTarget*>(object)->vtable_10 = &data_102f5620;
        static_cast<TripleVtableDestroyTarget*>(object)->vtable_A8 = &data_102f5630;
        static_cast<TripleVtableDestroyTarget*>(object)->vtable_A4 = &data_102f5648;
        fn_03a3c398((char*)object + 0x1D4, 2U);
        fn_03a3c398((char*)object + 0x1C4, 2U);
        fn_03605650(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10486f94, data_10488388, data_102f510c, Pointer,
                            data_10486700, data_10486f80, data_102f50fc, Pointer, data_104866fc,
                            data_10486f7c, data_102f50ec, Pointer, data_104866f8, data_10486f78,
                            data_102f50ac);

extern "C" bool fn_035f3290(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" unsigned char data_102f511c[];

extern "C" void* fn_035f338c() { return data_102f511c; }

extern "C" unsigned int fn_035f3434(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_035f343c(const void* owner, unsigned int index) {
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

extern "C" const void* fn_035f348c(const void* owner, unsigned int index) {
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

extern "C" const float data_102f51e8;

extern "C" float fn_035f34ac(void* p) { return data_102f51e8; }
