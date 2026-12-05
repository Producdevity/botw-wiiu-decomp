#include "botw/teardown.h"
#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" const unsigned char data_1024fd08[];

extern "C" const unsigned char data_1024fd18[];

extern "C" const unsigned char data_1024fd30[];

extern "C" void fn_03008534(void* object, unsigned flags);

extern "C" void fn_0300d268(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table_1 = data_1024fd08;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 16) =
            dispatch_table_1;
        const unsigned char* const dispatch_table_2 = data_1024fd18;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 168) =
            dispatch_table_2;
        const unsigned char* const dispatch_table_3 = data_1024fd30;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 164) =
            dispatch_table_3;
        fn_03008534(object, 0);
        void* const memory = (flags & 1) ? object : 0;
        if (memory)
            fn_0308e6d0(memory);
    }
}

extern "C" unsigned data_105453ec;

extern "C" float data_105453f0;

extern "C" float data_105453f4;

extern "C" unsigned data_105453f8;

extern "C" const float data_1024f820;

extern "C" const float data_1024f824;

extern "C" void fn_0300d540() {
    data_105453ec = 0;
    data_105453f0 = data_1024f820;
    data_105453f4 = data_1024f824;
    data_105453f8 = 0x8004efu;
}

extern "C" unsigned int fn_0300d8cc(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_0300d8d4(const void* owner, unsigned int index) {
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

extern "C" const void* fn_0300d924(const void* owner, unsigned int index) {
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

extern "C" const float data_1024f828;

extern "C" float fn_0300d944(void* p) { return data_1024f828; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104917e0, data_104917e4, data_1024f73c, Pointer,
                            data_10486708, data_10486fec, data_1024f72c, Pointer, data_10486700,
                            data_10486f80, data_1024f71c, Token, data_104866fc, data_10486f7c,
                            data_1024f70c, Token, data_104866f8, data_10486f78, data_1024f6cc);

extern "C" bool fn_0300e064(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" unsigned char data_1024f75c[];

extern "C" void* fn_0300e1a4() { return data_1024f75c; }
