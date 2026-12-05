#include "botw/teardown.h"
#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" const unsigned char data_1023bb90[];

extern "C" const unsigned char data_1023bba0[];

extern "C" const unsigned char data_1023bbb8[];

extern "C" void fn_03008534(void* object, unsigned flags);

extern "C" void fn_02f9e548(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table_1 = data_1023bb90;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 16) =
            dispatch_table_1;
        const unsigned char* const dispatch_table_2 = data_1023bba0;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 168) =
            dispatch_table_2;
        const unsigned char* const dispatch_table_3 = data_1023bbb8;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 164) =
            dispatch_table_3;
        fn_03008534(object, 0);
        void* const memory = (flags & 1) ? object : 0;
        if (memory)
            fn_0308e6d0(memory);
    }
}

extern "C" unsigned data_10540ce0;

extern "C" float data_10540ce4;

extern "C" float data_10540ce8;

extern "C" unsigned data_10540cec;

extern "C" const float data_1023b6ac;

extern "C" const float data_1023b6b0;

extern "C" void fn_02f9e640() {
    data_10540ce0 = 0;
    data_10540ce4 = data_1023b6ac;
    data_10540ce8 = data_1023b6b0;
    data_10540cec = 0x8004efu;
}

extern "C" unsigned int fn_02f9e9d8(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_02f9e9e0(const void* owner, unsigned int index) {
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

extern "C" const void* fn_02f9ea30(const void* owner, unsigned int index) {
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

extern "C" const float data_1023b6b4;

extern "C" float fn_02f9ea50(void* p) { return data_1023b6b4; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104920b0, data_104920b4, data_1023b5d4, Pointer,
                            data_10486708, data_10486fec, data_1023b5c4, Pointer, data_10486700,
                            data_10486f80, data_1023b5b4, Token, data_104866fc, data_10486f7c,
                            data_1023b5a4, Token, data_104866f8, data_10486f78, data_1023b564);

extern "C" bool fn_02f9f170(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" unsigned char data_1023b5f4[];

extern "C" void* fn_02f9f2b0() { return data_1023b5f4; }
