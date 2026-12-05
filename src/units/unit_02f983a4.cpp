#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02ece85c(void*, unsigned);

extern "C" void fn_03008534(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030c18dc(void*, unsigned);

extern "C" char data_102398a0;

extern "C" char data_102398b0;

extern "C" char data_102398c8;

extern "C" void fn_02f96f88(void* object, int flags) {
    if (object != 0) {
        *(void**)((char*)object + 0x10) = &data_102398a0;
        *(void**)((char*)object + 0xA8) = &data_102398b0;
        *(void**)((char*)object + 0xA4) = &data_102398c8;
        fn_030c18dc((char*)object + 0x1C04, 2);
        fn_02ece85c((char*)object + 0x1B6C, 2);
        fn_03008534(object, 0);
        if ((unsigned short)(flags & 1)) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" unsigned int fn_02f98934(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_02f9893c(const void* owner, unsigned int index) {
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

extern "C" const void* fn_02f9898c(const void* owner, unsigned int index) {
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

extern "C" const float data_10239820;

extern "C" float fn_02f989ac(void* p) { return data_10239820; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048f548, data_10492094, data_10239744, Pointer,
                            data_10486708, data_10486fec, data_10239734, Pointer, data_10486700,
                            data_10486f80, data_10239724, Token, data_104866fc, data_10486f7c,
                            data_10239714, Token, data_104866f8, data_10486f78, data_102396d4);

extern "C" bool fn_02f990cc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" bool fn_02f9920c(void* p) { return false; }

extern "C" unsigned char data_10239754[];

extern "C" void* fn_02f99214() { return data_10239754; }
