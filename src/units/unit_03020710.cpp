#include "botw/teardown.h"
#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_10545e64[];

extern "C" void* fn_030202c8() { return data_10545e64; }

extern "C" const unsigned char data_10253be0[];

extern "C" const unsigned char data_10253bf0[];

extern "C" const unsigned char data_10253c08[];

extern "C" void fn_03008534(void* object, unsigned flags);

extern "C" void fn_030202fc(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table_1 = data_10253be0;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 16) =
            dispatch_table_1;
        const unsigned char* const dispatch_table_2 = data_10253bf0;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 168) =
            dispatch_table_2;
        const unsigned char* const dispatch_table_3 = data_10253c08;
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

extern "C" Holder data_10545fbc;

extern "C" int fn_030204a0() {
    ((Action)data_10545fbc.vtable[7])(&data_10545fbc);
    return data_10545fbc.value;
}

extern "C" unsigned int fn_03020cac(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_03020cb4(const void* owner, unsigned int index) {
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

extern "C" const void* fn_03020d04(const void* owner, unsigned int index) {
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

extern "C" const float data_102536f0;

extern "C" float fn_03020d24(void* p) { return data_102536f0; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10492198, data_1049219c, data_10253614, Pointer,
                            data_10486708, data_10486fec, data_10253604, Pointer, data_10486700,
                            data_10486f80, data_102535f4, Token, data_104866fc, data_10486f7c,
                            data_102535e4, Token, data_104866f8, data_10486f78, data_102535a4);

extern "C" bool fn_03021444(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
