#include "botw/teardown.h"
#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_03043c88(void* p) { return true; }

extern "C" void fn_03043c90(int a0) {}

extern "C" const unsigned char data_102598c8[];

extern "C" const unsigned char data_102598d8[];

extern "C" const unsigned char data_102598f0[];

extern "C" void fn_03008534(void* object, unsigned flags);

extern "C" void fn_03043ccc(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table_1 = data_102598c8;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 16) =
            dispatch_table_1;
        const unsigned char* const dispatch_table_2 = data_102598d8;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 168) =
            dispatch_table_2;
        const unsigned char* const dispatch_table_3 = data_102598f0;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 164) =
            dispatch_table_3;
        fn_03008534(object, 0);
        void* const memory = (flags & 1) ? object : 0;
        if (memory)
            fn_0308e6d0(memory);
    }
}

extern "C" void* data_1046989c;

extern "C" void fn_02e6faec(void* p, float v);

extern "C" void fn_02e6faf4(void*, int, int);

extern "C" int fn_02e898f0(int);

extern "C" void fn_03043dcc(void*);

namespace {
struct Child {
    char unknown_0[1440];
    float value;
};
struct Owner {
    char unknown_0[0x1B68];
    Child* child;
};
struct Settings {
    char unknown_0[88];
    int level;
};
} // namespace

extern "C" void fn_03043e0c(void* object) {
    if (((Owner*)object)->child != 0) {
        fn_03043dcc(object);
        Child* child = ((Owner*)object)->child;
        fn_02e6faec(child, child->value);
        int level = fn_02e898f0(((Settings*)data_1046989c)->level);
        if (level > 20) {
            level = 20;
        }
        fn_02e6faf4(((Owner*)object)->child, level, 0);
    }
}

struct Holder {
    int value;
    void* const* vtable;
};

typedef void (*Action)(Holder*);

extern "C" Holder data_10547f1c;

extern "C" int fn_03043e90() {
    ((Action)data_10547f1c.vtable[7])(&data_10547f1c);
    return data_10547f1c.value;
}

extern "C" unsigned int fn_030445a0(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_030445a8(const void* owner, unsigned int index) {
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

extern "C" const void* fn_030445f8(const void* owner, unsigned int index) {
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

extern "C" const float data_102593c8;

extern "C" float fn_03044618(void* p) { return data_102593c8; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104917d0, data_104917d4, data_102592e4, Pointer,
                            data_10486708, data_10486fec, data_102592d4, Pointer, data_10486700,
                            data_10486f80, data_102592c4, Token, data_104866fc, data_10486f7c,
                            data_102592b4, Token, data_104866f8, data_10486f78, data_10259274);

extern "C" bool fn_03044d38(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
