#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

typedef unsigned (*Fn)(void*);

extern "C" unsigned char fn_03008640(void* p) {
    void* const* vt = *(void* const**)((char*)p + 12);
    return ((Fn)vt[283])(p);
}

extern "C" unsigned char data_1054a4ec[];

extern "C" void* fn_03009f8c(void* context, int index, int flags);

extern "C" void* fn_030450a4(void* entry);

extern "C" void* fn_0300a010(void* context, int index, int flags) {
    void* entry = fn_03009f8c(context, index, flags);
    void* result = data_1054a4ec;
    if (entry != 0) {
        result = fn_030450a4(entry);
    }
    return result;
}

extern "C" void* fn_030450fc(void* entry);

extern "C" void* fn_0300a04c(void* context, int index, int flags) {
    void* entry = fn_03009f8c(context, index, flags);
    void* result = data_1054a4ec;
    if (entry != 0) {
        result = fn_030450fc(entry);
    }
    return result;
}

extern "C" void* fn_031a7f40(void* entry);

extern "C" void* fn_0300a0d8(void* context, int index, int flags) {
    void* entry = fn_03009f8c(context, index, flags);
    void* result = data_1054a4ec;
    if (entry != 0) {
        result = fn_031a7f40(entry);
    }
    return result;
}

typedef int s32;

extern "C" void fn_0304aca8(void*, void*);

extern "C" void fn_030be630(void*, void*);

extern "C" int fn_03a40780(void);

extern "C" void* data_1046bdd8;

namespace {
struct Globals {
    unsigned char padding_0[0x40688];
    void* context;
};
} // namespace

extern "C" s32 fn_0300ba84(void) {
    s32 created;

    created = fn_03a40780();
    if (created != 0) {
        fn_030be630((void*)created, ((Globals*)data_1046bdd8)->context);
        fn_0304aca8(data_1046bdd8, (void*)created);
    }
    return created;
}

extern "C" unsigned int fn_0300c9ac(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_0300c9b4(const void* owner, unsigned int index) {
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

extern "C" const void* fn_0300ca04(const void* owner, unsigned int index) {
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

extern "C" const float data_1024f170;

extern "C" float fn_0300ca24(void* p) { return data_1024f170; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10486708, data_10486fec, data_1024f0a8, Pointer,
                            data_10486700, data_10486f80, data_1024f098, Pointer, data_104866fc,
                            data_10486f7c, data_1024f088, Pointer, data_104866f8, data_10486f78,
                            data_1024efd8);

extern "C" bool fn_0300d0f4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
