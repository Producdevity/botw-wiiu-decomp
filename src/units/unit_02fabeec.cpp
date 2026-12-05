#include "botw/teardown.h"
#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" const unsigned char data_10240440[];

extern "C" const unsigned char data_10240450[];

extern "C" const unsigned char data_10240468[];

extern "C" void fn_03008534(void* object, unsigned flags);

extern "C" void fn_02fabcc8(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table_1 = data_10240440;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 16) =
            dispatch_table_1;
        const unsigned char* const dispatch_table_2 = data_10240450;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 168) =
            dispatch_table_2;
        const unsigned char* const dispatch_table_3 = data_10240468;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 164) =
            dispatch_table_3;
        fn_03008534(object, 0);
        void* const memory = (flags & 1) ? object : 0;
        if (memory)
            fn_0308e6d0(memory);
    }
}

extern "C" unsigned data_10541a68;

extern "C" float data_10541a6c;

extern "C" float data_10541a70;

extern "C" unsigned data_10541a74;

extern "C" const float data_1023ff60;

extern "C" const float data_1023ff64;

extern "C" void fn_02fabeec() {
    data_10541a68 = 0;
    data_10541a6c = data_1023ff60;
    data_10541a70 = data_1023ff64;
    data_10541a74 = 0x8004efu;
}

extern "C" unsigned int fn_02fac284(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_02fac28c(const void* owner, unsigned int index) {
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

extern "C" const void* fn_02fac2dc(const void* owner, unsigned int index) {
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

extern "C" const float data_1023ff54;

extern "C" float fn_02fac2fc(void* p) { return data_1023ff54; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104915f0, data_104920e8, data_1023fe7c, Pointer,
                            data_10486708, data_10486fec, data_1023fe6c, Pointer, data_10486700,
                            data_10486f80, data_1023fe5c, Token, data_104866fc, data_10486f7c,
                            data_1023fe4c, Token, data_104866f8, data_10486f78, data_1023fe0c);

extern "C" bool fn_02faca1c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" bool fn_02facb5c(void* p) { return false; }

extern "C" unsigned char data_1023fe8c[];

extern "C" void* fn_02facb64() { return data_1023fe8c; }
