#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"
#include "botw/bounded_record_lookup.h"

extern "C" void fn_035eed70(void* p) { *(int*)((char*)p + 996) = -1; }

extern "C" void fn_035eed7c(void* p) { *((unsigned char*)p + 1004) = 1; }

extern "C" const unsigned char data_102f3c50[];

extern "C" const unsigned char data_102f3c60[];

extern "C" const unsigned char data_102f3c78[];

extern "C" void fn_03605650(void* object, unsigned flags);

extern "C" void fn_035eefd4(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table_1 = data_102f3c50;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 16) =
            dispatch_table_1;
        const unsigned char* const dispatch_table_2 = data_102f3c60;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 168) =
            dispatch_table_2;
        const unsigned char* const dispatch_table_3 = data_102f3c78;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 164) =
            dispatch_table_3;
        fn_03605650(object, 0);
        void* const memory = (flags & 1) ? object : 0;
        if (memory)
            fn_0308e6d0(memory);
    }
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10492250, data_10495b34, data_102f3754, Pointer,
                            data_10486700, data_10486f80, data_102f3744, Pointer, data_104866fc,
                            data_10486f7c, data_102f3734, Pointer, data_104866f8, data_10486f78,
                            data_102f368c);

extern "C" bool fn_035ef4d4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" unsigned char data_102f3764[];

extern "C" void* fn_035ef5d0() { return data_102f3764; }

extern "C" unsigned int fn_035ef674(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_035ef67c(const void* owner, unsigned int index) {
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

extern "C" const void* fn_035ef6cc(const void* owner, unsigned int index) {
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

extern "C" const float data_102f382c;

extern "C" float fn_035ef6ec(void* p) { return data_102f382c; }
