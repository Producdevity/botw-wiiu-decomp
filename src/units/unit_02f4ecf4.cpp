#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_10531fac[];

extern "C" void* fn_02f4ca08() { return data_10531fac; }

extern "C" unsigned char data_1053210c[];

extern "C" unsigned char data_1053213c[];

extern "C" void fn_03082c70(void*, int, int);

extern "C" unsigned* fn_03a38bf4(unsigned* context);

namespace {
struct Table {
    unsigned count;
    int entries;
};
} // namespace

extern "C" void fn_02f4d720(int unused, unsigned int index, int value) {
    unsigned int context;
    int entry;

    if (index < 4U) {
        fn_03a38bf4(&context);
        entry = ((Table*)data_1053213c)->entries;
        if (index < ((Table*)data_1053213c)->count) {
            entry += index * 8;
        }
        fn_03082c70(data_1053210c, entry, value);
    }
}

extern "C" void fn_02e733d0(int);

extern "C" void fn_02f4df50(int value) { fn_02e733d0(value + 7412); }

extern "C" unsigned int fn_02f4f5b8(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_02f4f5c0(const void* owner, unsigned int index) {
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

extern "C" const void* fn_02f4f610(const void* owner, unsigned int index) {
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

extern "C" const float data_1022da7c;

extern "C" float fn_02f4f630(void* p) { return data_1022da7c; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104917d8, data_104917dc, data_1022d9a4, Pointer,
                            data_10486708, data_10486fec, data_1022d994, Pointer, data_10486700,
                            data_10486f80, data_1022d984, Token, data_104866fc, data_10486f7c,
                            data_1022d974, Token, data_104866f8, data_10486f78, data_1022d934);

extern "C" bool fn_02f4fd50(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" bool fn_02f4fe90(void* p) { return true; }

extern "C" unsigned char data_1022d9c4[];

extern "C" void* fn_02f4fe98() { return data_1022d9c4; }
