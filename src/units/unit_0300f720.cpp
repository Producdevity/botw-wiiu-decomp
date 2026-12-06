#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0305d994(void*, unsigned);

extern "C" void fn_03008534(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" int data_10250b38;

extern "C" int data_10250b48;

extern "C" int data_10250b60;

namespace {
struct TripleVtableDestroyTarget {
    char unknown_0[0x10];
    void* vtable_10;
    char unknown_14[0x90];
    void* vtable_A4;
    void* vtable_A8;
};
} // namespace

extern "C" void fn_0300efec(void* object, int flags) {
    if (object != 0) {
        static_cast<TripleVtableDestroyTarget*>(object)->vtable_10 = &data_10250b38;
        static_cast<TripleVtableDestroyTarget*>(object)->vtable_A8 = &data_10250b48;
        static_cast<TripleVtableDestroyTarget*>(object)->vtable_A4 = &data_10250b60;
        fn_0305d994((char*)object + 0x1B68, 2U);
        fn_03008534(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" int fn_0300f604(int value) { return value - 122; }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0300fc6c(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_0300fd40(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned int fn_0300fe54(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_0300fe5c(const void* owner, unsigned int index) {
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

extern "C" const void* fn_0300feac(const void* owner, unsigned int index) {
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

extern "C" const float data_10250650;

extern "C" float fn_0300fecc(void* p) { return data_10250650; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10491948, data_1049194c, data_102504e4, Pointer,
                            data_10486708, data_10486fec, data_102504d4, Pointer, data_10486700,
                            data_10486f80, data_102504c4, Token, data_104866fc, data_10486f7c,
                            data_102504b4, Token, data_104866f8, data_10486f78, data_1025040c);

extern "C" bool fn_030105ec(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" bool fn_0301072c(void* p) { return true; }

extern "C" unsigned char data_10250504[];

extern "C" void* fn_03010734() { return data_10250504; }
