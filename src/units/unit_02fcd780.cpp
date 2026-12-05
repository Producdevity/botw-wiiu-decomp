#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02fccbcc(void* p) { return true; }

extern "C" void fn_02e6bf5c(void* object, unsigned flags);

extern "C" void fn_03008534(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_02e6bbd8(void*, unsigned);

extern "C" char data_10244d00;

extern "C" char data_10244d10;

extern "C" char data_10244d28;

extern "C" void fn_02fccc2c(void* object, int flags) {
    if (object != 0) {
        *(void**)((char*)object + 0x10) = &data_10244d00;
        *(void**)((char*)object + 0xA8) = &data_10244d10;
        *(void**)((char*)object + 0xA4) = &data_10244d28;
        fn_02e6bbd8((char*)object + 0x1BB0, 2);
        fn_02e6bf5c((char*)object + 0x1B8C, 2);
        fn_03008534(object, 0);
        if ((unsigned short)(flags & 1)) {
            fn_0308e6d0(object);
        }
    }
}

// TYPE-UNRESOLVED flags
// TYPE-UNRESOLVED flags

struct Holder {
    int value;
    void* const* vtable;
};

typedef void (*Action)(Holder*);

extern "C" Holder data_105427ec;

extern "C" int fn_02fcd3a4() {
    ((Action)data_105427ec.vtable[7])(&data_105427ec);
    return data_105427ec.value;
}

extern "C" bool fn_02fce010(void* p) { return false; }

extern "C" unsigned int fn_02fce14c(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_02fce154(const void* owner, unsigned int index) {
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

extern "C" const void* fn_02fce1a4(const void* owner, unsigned int index) {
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

extern "C" const float data_102446a8;

extern "C" float fn_02fce1c4(void* p) { return data_102446a8; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10492100, data_10492104, data_10244540, Pointer,
                            data_10486708, data_10486fec, data_10244530, Pointer, data_10486700,
                            data_10486f80, data_10244520, Token, data_104866fc, data_10486f7c,
                            data_10244510, Token, data_104866f8, data_10486f78, data_102444d0);

extern "C" bool fn_02fce8e4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
