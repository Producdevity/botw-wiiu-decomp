#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_10546114[];

extern "C" void* fn_030217d4() { return data_10546114; }

namespace {
struct Component {
    char padding_0[0x10];
    int* table_10;
    char padding_14[0x90];
    int* table_a4;
    int* table_a8;
    char padding_ac[0x1AC0];
    char member[1];
};
} // namespace

extern "C" void fn_02e6cc74(void*, int);

extern "C" void fn_03008534(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" int data_102543f0;

extern "C" int data_10254400;

extern "C" int data_10254418;

extern "C" void fn_03021808(void* object, int flags) {
    if (object != 0) {
        ((Component*)object)->table_10 = &data_102543f0;
        ((Component*)object)->table_a8 = &data_10254400;
        ((Component*)object)->table_a4 = &data_10254418;
        fn_02e6cc74(((Component*)object)->member, 2);
        fn_03008534(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_03021a40(void*, void*, void*);

extern "C" void fn_03a3fd18(void*);

namespace {
struct Owner {
    unsigned char padding_0[0x1B68];
    void* slot;
};
} // namespace

extern "C" void fn_03021dc4(void* object) {
    void* slot = ((Owner*)object)->slot;
    if (slot != (void*)-1) {
        fn_03021a40(object, slot, 0);
        fn_03a3fd18(object);
    }
}

struct Holder {
    int value;
    void* const* vtable;
};

typedef void (*Action)(Holder*);

extern "C" Holder data_1054626c;

extern "C" int fn_03021e0c() {
    ((Action)data_1054626c.vtable[7])(&data_1054626c);
    return data_1054626c.value;
}

extern "C" unsigned int fn_03022a24(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_03022a2c(const void* owner, unsigned int index) {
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

extern "C" const void* fn_03022a7c(const void* owner, unsigned int index) {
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

extern "C" const float data_10253df4;

extern "C" float fn_03022a9c(void* p) { return data_10253df4; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104921a0, data_104921a4, data_10253d0c, Pointer,
                            data_10486708, data_10486fec, data_10253cfc, Pointer, data_10486700,
                            data_10486f80, data_10253cec, Token, data_104866fc, data_10486f7c,
                            data_10253cdc, Token, data_104866f8, data_10486f78, data_10253c9c);

extern "C" bool fn_030231bc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
