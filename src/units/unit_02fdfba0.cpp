#include "botw/teardown.h"
#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" const unsigned char data_10248fe8[];

extern "C" const unsigned char data_10248ff8[];

extern "C" const unsigned char data_10249010[];

extern "C" void fn_03008534(void* object, unsigned flags);

extern "C" void fn_02fdf908(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table_1 = data_10248fe8;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 16) =
            dispatch_table_1;
        const unsigned char* const dispatch_table_2 = data_10248ff8;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 168) =
            dispatch_table_2;
        const unsigned char* const dispatch_table_3 = data_10249010;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 164) =
            dispatch_table_3;
        fn_03008534(object, 0);
        void* const memory = (flags & 1) ? object : 0;
        if (memory)
            fn_0308e6d0(memory);
    }
}

struct Holder {
    int value;
    void* const* vtable;
};

typedef void (*Action)(Holder*);

extern "C" Holder data_105436dc;

extern "C" int fn_02fdfa00() {
    ((Action)data_105436dc.vtable[7])(&data_105436dc);
    return data_105436dc.value;
}

extern "C" unsigned int fn_02fdff40(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_02fdff48(const void* owner, unsigned int index) {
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

extern "C" const void* fn_02fdff98(const void* owner, unsigned int index) {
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

extern "C" const float data_10248b0c;

extern "C" float fn_02fdffb8(void* p) { return data_10248b0c; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1049212c, data_10492130, data_10248a1c, Pointer,
                            data_10486708, data_10486fec, data_10248a0c, Pointer, data_10486700,
                            data_10486f80, data_102489fc, Token, data_104866fc, data_10486f7c,
                            data_102489ec, Token, data_104866f8, data_10486f78, data_102489ac);

extern "C" bool fn_02fe06d8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
