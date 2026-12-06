#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_105436f4[];

extern "C" void* fn_02fe0a60() { return data_105436f4; }

typedef int s32;

extern "C" void fn_02e83c84(void*, void*);

extern "C" void fn_02fe1840(s32 object, void* context) {
    fn_02e83c84((void*)(object + 0x1BDC), context);
    fn_02e83c84((void*)(object + 0x1CA0), context);
}

extern "C" void fn_02e6d924(void*, void*);

extern "C" void fn_02fe3d80(void*, int);

namespace {
struct ListCallTarget {
    char unknown_0[0x1DF8];
    char list[1];
};
} // namespace

extern "C" void fn_02fe40f8(void* object, int mode, int value) {
    if (mode == 1) {
        fn_02fe3d80(object, 8);
    } else if (mode == 2) {
        fn_02fe3d80(object, 1);
    }
    fn_02fe3d80(object, 2);
    fn_02e6d924(static_cast<ListCallTarget*>(object)->list, reinterpret_cast<void*>(value));
}

extern "C" void fn_02e6dc50(int);

extern "C" void fn_02fe41c4(int value) { fn_02e6dc50(value + 7672); }

struct Holder {
    int value;
    void* const* vtable;
};

typedef void (*Action)(Holder*);

extern "C" Holder data_1054384c;

extern "C" int fn_02fe46b0() {
    ((Action)data_1054384c.vtable[7])(&data_1054384c);
    return data_1054384c.value;
}

extern "C" void fn_03a3fd18(void* p);

extern "C" void fn_02fe735c(void* object) { fn_03a3fd18(object); }

extern "C" void fn_02fe79dc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02fe7ad8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02fe7bac(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02fe7bc0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02fe7bd4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02fe7ca8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" unsigned int fn_02fe7e9c(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_02fe7ea4(const void* owner, unsigned int index) {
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

extern "C" const void* fn_02fe7ef4(const void* owner, unsigned int index) {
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

extern "C" const float data_102493a8;

extern "C" float fn_02fe7f14(void* p) { return data_102493a8; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1049175c, data_10491760, data_102492b0, Pointer,
                            data_10486708, data_10486fec, data_10249258, Pointer, data_10486700,
                            data_10486f80, data_10249248, Token, data_104866fc, data_10486f7c,
                            data_10249238, Token, data_104866f8, data_10486f78, data_10249128);

extern "C" bool fn_02fe873c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
