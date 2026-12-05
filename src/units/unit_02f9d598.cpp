#include "botw/teardown.h"
#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02f9cd08(void* p) { return true; }

extern "C" const unsigned char data_1023b4f4[];

extern "C" const unsigned char data_1023b504[];

extern "C" const unsigned char data_1023b51c[];

extern "C" void fn_03008534(void* object, unsigned flags);

extern "C" void fn_02f9cd50(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table_1 = data_1023b4f4;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 16) =
            dispatch_table_1;
        const unsigned char* const dispatch_table_2 = data_1023b504;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 168) =
            dispatch_table_2;
        const unsigned char* const dispatch_table_3 = data_1023b51c;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 164) =
            dispatch_table_3;
        fn_03008534(object, 0);
        void* const memory = (flags & 1) ? object : 0;
        if (memory)
            fn_0308e6d0(memory);
    }
}

extern "C" unsigned int fn_02f9dbc8(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_02f9dbd0(const void* owner, unsigned int index) {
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

extern "C" const void* fn_02f9dc20(const void* owner, unsigned int index) {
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

extern "C" const float data_1023affc;

extern "C" float fn_02f9dc40(void* p) { return data_1023affc; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104920a8, data_104920ac, data_1023af04, Pointer,
                            data_10486708, data_10486fec, data_1023aef4, Pointer, data_10486700,
                            data_10486f80, data_1023aee4, Token, data_104866fc, data_10486f7c,
                            data_1023aed4, Token, data_104866f8, data_10486f78, data_1023ae94);

extern "C" bool fn_02f9e3c0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" bool fn_02f9e500(void* p) { return true; }

extern "C" unsigned char data_1023af24[];

extern "C" void* fn_02f9e508() { return data_1023af24; }
