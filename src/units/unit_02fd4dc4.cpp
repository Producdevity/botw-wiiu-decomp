#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

namespace {
struct Component {
    char unknown_0[0x10];
    int* table_10;
    char unknown_14[0x90];
    int* table_a4;
    int* table_a8;
    char unknown_ac[0x1AC0];
    char member[1];
};
} // namespace

extern "C" void fn_030bb614(void*, unsigned);

extern "C" void fn_03008534(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" int data_10246868;

extern "C" int data_10246878;

extern "C" int data_10246890;

extern "C" void fn_02fd44a4(void* object, int flags) {
    if (object != 0) {
        ((Component*)object)->table_10 = &data_10246868;
        ((Component*)object)->table_a8 = &data_10246878;
        ((Component*)object)->table_a4 = &data_10246890;
        fn_030bb614(((Component*)object)->member, 2U);
        fn_03008534(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02fd4568(void* context) {
    if (!context)
        context = fn_0308e578(8);
    if (context) {
        *static_cast<unsigned*>(context) = 0xffffffffu;
        *reinterpret_cast<unsigned char*>(static_cast<unsigned char*>(context) + 4) = 0;
    }
    return context;
}

struct Holder {
    int value;
    void* const* vtable;
};

typedef void (*Action)(Holder*);

extern "C" Holder data_10542e18;

extern "C" int fn_02fd46ec() {
    ((Action)data_10542e18.vtable[7])(&data_10542e18);
    return data_10542e18.value;
}

extern "C" void fn_02fd47f8(void* object) {
    *(int*)object = -1;
    *(unsigned char*)((char*)object + 4) = 0;
}

extern "C" bool fn_02fd480c(void* object) { return (*(int*)((char*)object + 7124)) != -1; }

extern "C" unsigned int fn_02fd56c4(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_02fd56cc(const void* owner, unsigned int index) {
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

extern "C" const void* fn_02fd571c(const void* owner, unsigned int index) {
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

extern "C" const float data_10246074;

extern "C" float fn_02fd573c(void* p) { return data_10246074; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10491edc, data_10492120, data_10245fac, Pointer,
                            data_10486708, data_10486fec, data_10245f9c, Pointer, data_10486700,
                            data_10486f80, data_10245f8c, Token, data_104866fc, data_10486f7c,
                            data_10245f7c, Token, data_104866f8, data_10486f78, data_10245f3c);

extern "C" bool fn_02fd5e5c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
