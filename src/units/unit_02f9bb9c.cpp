#include "botw/teardown.h"
#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02f9b334(void* p) { return true; }

extern "C" const unsigned char data_1023ae28[];

extern "C" const unsigned char data_1023ae38[];

extern "C" const unsigned char data_1023ae50[];

extern "C" void fn_03008534(void* object, unsigned flags);

extern "C" void fn_02f9b364(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table_1 = data_1023ae28;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 16) =
            dispatch_table_1;
        const unsigned char* const dispatch_table_2 = data_1023ae38;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 168) =
            dispatch_table_2;
        const unsigned char* const dispatch_table_3 = data_1023ae50;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 164) =
            dispatch_table_3;
        fn_03008534(object, 0);
        void* const memory = (flags & 1) ? object : 0;
        if (memory)
            fn_0308e6d0(memory);
    }
}

typedef int s32;

extern "C" void fn_03606750(void*, int);

extern "C" int fn_03a3e8ac(void*);

extern "C" s32 fn_02f9b474(void* object) {
    if (fn_03a3e8ac(object) == 0) {
        fn_03606750(object, -1);
        return 1;
    }
    return 0;
}

struct Holder {
    int value;
    void* const* vtable;
};

typedef void (*Action)(Holder*);

extern "C" Holder data_105409a8;

extern "C" int fn_02f9b720() {
    ((Action)data_105409a8.vtable[7])(&data_105409a8);
    return data_105409a8.value;
}

extern "C" bool fn_02f9c2f8(void* p) { return false; }

extern "C" unsigned int fn_02f9c430(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_02f9c438(const void* owner, unsigned int index) {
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

extern "C" const void* fn_02f9c488(const void* owner, unsigned int index) {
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

extern "C" const float data_1023a85c;

extern "C" float fn_02f9c4a8(void* p) { return data_1023a85c; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104920a0, data_104920a4, data_1023a6dc, Pointer,
                            data_10486708, data_10486fec, data_1023a6cc, Pointer, data_10486700,
                            data_10486f80, data_1023a6bc, Token, data_104866fc, data_10486f7c,
                            data_1023a6ac, Token, data_104866f8, data_10486f78, data_1023a66c);

extern "C" bool fn_02f9cbc8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
