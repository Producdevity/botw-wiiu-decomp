#include "botw/teardown.h"
#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" const unsigned char data_1023d968[];

extern "C" const unsigned char data_1023d978[];

extern "C" const unsigned char data_1023d990[];

extern "C" void fn_03008534(void* object, unsigned flags);

extern "C" void fn_02fa487c(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table_1 = data_1023d968;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 16) =
            dispatch_table_1;
        const unsigned char* const dispatch_table_2 = data_1023d978;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 168) =
            dispatch_table_2;
        const unsigned char* const dispatch_table_3 = data_1023d990;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 164) =
            dispatch_table_3;
        fn_03008534(object, 0);
        void* const memory = (flags & 1) ? object : 0;
        if (memory)
            fn_0308e6d0(memory);
    }
}

extern "C" unsigned data_10541428;

extern "C" float data_1054142c;

extern "C" float data_10541430;

extern "C" unsigned data_10541434;

extern "C" const float data_1023d484;

extern "C" const float data_1023d488;

extern "C" void fn_02fa4a64() {
    data_10541428 = 0;
    data_1054142c = data_1023d484;
    data_10541430 = data_1023d488;
    data_10541434 = 0x8004efu;
}

extern "C" unsigned int fn_02fa4df0(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_02fa4df8(const void* owner, unsigned int index) {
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

extern "C" const void* fn_02fa4e48(const void* owner, unsigned int index) {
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

extern "C" const float data_1023d48c;

extern "C" float fn_02fa4e68(void* p) { return data_1023d48c; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104920c0, data_104920c4, data_1023d394, Pointer,
                            data_10486708, data_10486fec, data_1023d384, Pointer, data_10486700,
                            data_10486f80, data_1023d374, Token, data_104866fc, data_10486f7c,
                            data_1023d364, Token, data_104866f8, data_10486f78, data_1023d324);

extern "C" bool fn_02fa5588(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" unsigned char data_1023d3b4[];

extern "C" void* fn_02fa56c8() { return data_1023d3b4; }
