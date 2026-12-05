#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"
#include "botw/bounded_record_lookup.h"

extern "C" void fn_03515224();

extern "C" void fn_035159e4();

extern "C" void fn_0351866c();

extern "C" int fn_03519720();

extern "C" int fn_035197b8();

extern "C" int fn_03519850();

extern "C" void fn_035fb84c() {
    if (fn_03519720() != 0) {
        fn_035159e4();
        return;
    }
    if (fn_035197b8() != 0) {
        fn_03515224();
        return;
    }
    if (fn_03519850() != 0) {
        fn_0351866c();
    }
}

extern "C" void fn_03515340();

extern "C" void fn_03515b00();

extern "C" void fn_03518708();

extern "C" void fn_035fb8b8() {
    if (fn_03519720() != 0) {
        fn_03515b00();
        return;
    }
    if (fn_035197b8() != 0) {
        fn_03515340();
        return;
    }
    if (fn_03519850() != 0) {
        fn_03518708();
    }
}

extern "C" void fn_035fb950(unsigned char* obj) {
    unsigned char* target = *(unsigned char**)(obj + 2120);
    if (target != 0) {
        target[165] = 1;
    }
}

extern "C" void fn_035fb968(unsigned char* obj) {
    unsigned char* target = *(unsigned char**)(obj + 2124);
    if (target != 0) {
        target[165] = 1;
    }
}

extern "C" void fn_035fc6c4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_035fc6d8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10492248, data_10495b3c, data_102f729c, Pointer,
                            data_10486700, data_10486f80, data_102f728c, Pointer, data_104866fc,
                            data_10486f7c, data_102f727c, Pointer, data_104866f8, data_10486f78,
                            data_102f716c);

extern "C" bool fn_035fc938(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" unsigned char data_102f72e4[];

extern "C" void* fn_035fca34() { return data_102f72e4; }

extern "C" unsigned int fn_035fcad8(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_035fcae0(const void* owner, unsigned int index) {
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

extern "C" const void* fn_035fcb30(const void* owner, unsigned int index) {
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

extern "C" const float data_102f7438;

extern "C" float fn_035fcb50(void* p) { return data_102f7438; }
