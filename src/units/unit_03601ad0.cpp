#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"
#include "botw/bounded_record_lookup.h"

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03600ef8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03600fcc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_036010c8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0360119c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

namespace {
struct Component {
    char unknown_0[0x10];
    int* table_10;
    char unknown_14[0x90];
    int* table_a4;
    int* table_a8;
    char unknown_ac[0x120];
    char member[1];
};
} // namespace

extern "C" void fn_03600208(void*, unsigned);

extern "C" void fn_03605650(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" int data_102f8340;

extern "C" int data_102f8350;

extern "C" int data_102f8368;

extern "C" void fn_036011f4(void* storage, int flags) {
    if (storage != 0) {
        ((Component*)storage)->table_10 = &data_102f8340;
        ((Component*)storage)->table_a8 = &data_102f8350;
        ((Component*)storage)->table_a4 = &data_102f8368;
        fn_03600208(((Component*)storage)->member, 2U);
        fn_03605650(storage, 0U);
        if (flags & 1) {
            fn_0308e6d0(storage);
        }
    }
}

namespace {
struct FlagsAccumulateTarget {
    char unknown_0[0x21C];
    int flags;
};
} // namespace

extern "C" int fn_03601358(void*, void*);

extern "C" void fn_03601550(void* object, void* other) {
    struct {
        int value;
    } local;

    static_cast<FlagsAccumulateTarget*>(object)->flags = 3;
    local.value = 0;
    if (fn_03601358(other, &local.value) != 0) {
        static_cast<FlagsAccumulateTarget*>(object)->flags |= local.value;
    }
}

namespace {}

extern "C" bool fn_03601674(int value) { return value == 18 || value == 19; }

extern "C" bool fn_036017ec(int value) { return value == 8 || value == 21 || value == 5; }

extern "C" void fn_03601acc(void*, void*, void*) {}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10492240, data_104922d0, data_102f7e04, Pointer,
                            data_10486700, data_10486f80, data_102f7df4, Pointer, data_104866fc,
                            data_10486f7c, data_102f7de4, Pointer, data_104866f8, data_10486f78,
                            data_102f7da4);

extern "C" bool fn_03601dd0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" bool fn_03601ecc(void* p) { return true; }

extern "C" unsigned char data_102f7e14[];

extern "C" void* fn_03601ed4() { return data_102f7e14; }

extern "C" unsigned int fn_03601f78(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_03601f80(const void* owner, unsigned int index) {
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

extern "C" const void* fn_03601fd0(const void* owner, unsigned int index) {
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

extern "C" const float data_102f7f3c;

extern "C" float fn_03601ff0(void* p) { return data_102f7f3c; }
