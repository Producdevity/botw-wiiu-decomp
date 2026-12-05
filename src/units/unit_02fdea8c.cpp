#include "botw/teardown.h"
#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02fde754(void* p) { return true; }

extern "C" bool fn_02fde75c(void* p) { return true; }

extern "C" const unsigned char data_10248940[];

extern "C" const unsigned char data_10248950[];

extern "C" const unsigned char data_10248968[];

extern "C" void fn_03008534(void* object, unsigned flags);

extern "C" void fn_02fde7f4(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table_1 = data_10248940;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 16) =
            dispatch_table_1;
        const unsigned char* const dispatch_table_2 = data_10248950;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 168) =
            dispatch_table_2;
        const unsigned char* const dispatch_table_3 = data_10248968;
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

extern "C" Holder data_10543588;

extern "C" int fn_02fdea00() {
    ((Action)data_10543588.vtable[7])(&data_10543588);
    return data_10543588.value;
}

extern "C" unsigned int fn_02fdf008(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_02fdf010(const void* owner, unsigned int index) {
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

extern "C" const void* fn_02fdf060(const void* owner, unsigned int index) {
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

extern "C" const float data_1024844c;

extern "C" float fn_02fdf080(void* p) { return data_1024844c; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10492124, data_10492128, data_1024837c, Pointer,
                            data_10486708, data_10486fec, data_1024836c, Pointer, data_10486700,
                            data_10486f80, data_1024835c, Token, data_104866fc, data_10486f7c,
                            data_1024834c, Token, data_104866f8, data_10486f78, data_1024830c);

extern "C" bool fn_02fdf7a0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
