#include "botw/teardown.h"
#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" const unsigned char data_102503a0[];

extern "C" const unsigned char data_102503b0[];

extern "C" const unsigned char data_102503c8[];

extern "C" void fn_03008534(void* object, unsigned flags);

extern "C" void fn_0300e1d8(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table_1 = data_102503a0;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 16) =
            dispatch_table_1;
        const unsigned char* const dispatch_table_2 = data_102503b0;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 168) =
            dispatch_table_2;
        const unsigned char* const dispatch_table_3 = data_102503c8;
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

extern "C" Holder data_105453fc;

extern "C" int fn_0300e2d0() {
    ((Action)data_105453fc.vtable[7])(&data_105453fc);
    return data_105453fc.value;
}

extern "C" unsigned int fn_0300e6e4(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_0300e6ec(const void* owner, unsigned int index) {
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

extern "C" const void* fn_0300e73c(const void* owner, unsigned int index) {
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

extern "C" const float data_1024fec0;

extern "C" float fn_0300e75c(void* p) { return data_1024fec0; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10491940, data_10491944, data_1024fde4, Pointer,
                            data_10486708, data_10486fec, data_1024fdd4, Pointer, data_10486700,
                            data_10486f80, data_1024fdc4, Token, data_104866fc, data_10486f7c,
                            data_1024fdb4, Token, data_104866f8, data_10486f78, data_1024fd74);

extern "C" bool fn_0300ee7c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
