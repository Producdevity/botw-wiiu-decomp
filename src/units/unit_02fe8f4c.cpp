#include "botw/teardown.h"
#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" const unsigned char data_1024a218[];

extern "C" const unsigned char data_1024a228[];

extern "C" const unsigned char data_1024a240[];

extern "C" void fn_03008534(void* object, unsigned flags);

extern "C" void fn_02fe8914(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table_1 = data_1024a218;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 16) =
            dispatch_table_1;
        const unsigned char* const dispatch_table_2 = data_1024a228;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 168) =
            dispatch_table_2;
        const unsigned char* const dispatch_table_3 = data_1024a240;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 164) =
            dispatch_table_3;
        fn_03008534(object, 0);
        void* const memory = (flags & 1) ? object : 0;
        if (memory)
            fn_0308e6d0(memory);
    }
}

extern "C" int data_1046b20c;

extern "C" int fn_02fe8d20() {
    int value = data_1046b20c;
    data_1046b20c = 5;
    return value;
}

struct Holder {
    int value;
    void* const* vtable;
};

typedef void (*Action)(Holder*);

extern "C" Holder data_105439d0;

extern "C" int fn_02fe8d34() {
    ((Action)data_105439d0.vtable[7])(&data_105439d0);
    return data_105439d0.value;
}

extern "C" unsigned int fn_02fe94fc(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_02fe9504(const void* owner, unsigned int index) {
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

extern "C" const void* fn_02fe9554(const void* owner, unsigned int index) {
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

extern "C" const float data_10249cfc;

extern "C" float fn_02fe9574(void* p) { return data_10249cfc; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10492134, data_10492138, data_10249bd4, Pointer,
                            data_10486708, data_10486fec, data_10249bc4, Pointer, data_10486700,
                            data_10486f80, data_10249bb4, Token, data_104866fc, data_10486f7c,
                            data_10249ba4, Token, data_104866f8, data_10486f78, data_10249b64);

extern "C" bool fn_02fe9c94(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
