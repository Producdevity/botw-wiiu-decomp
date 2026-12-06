#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_10542a04[];

extern "C" void* fn_02fcec9c() { return data_10542a04; }

typedef signed char s8;

extern "C" void fn_03a31898(void*, void*, void*, int);

namespace {
struct PendingChildTarget {
    unsigned char unknown_0[0x1B80];
    void* child;
    unsigned char unknown_1b84[4];
    s8 pending;
};
} // namespace

extern "C" void fn_02fd14e8(void* owner) {
    PendingChildTarget* self = static_cast<PendingChildTarget*>(owner);
    void* child = self->child;
    if (child != 0) {
        fn_03a31898(child, 0, 0, 1);
        self->pending = 1;
    }
}

extern "C" void fn_02fd1fe4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02fd20cc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02fd22a0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02fd2374(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned int fn_02fd248c(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_02fd2494(const void* owner, unsigned int index) {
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

extern "C" const void* fn_02fd24e4(const void* owner, unsigned int index) {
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

extern "C" const float data_10245108;

extern "C" float fn_02fd2504(void* p) { return data_10245108; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10492118, data_1049211c, data_10244f3c, Pointer,
                            data_10486708, data_10486fec, data_10244f2c, Pointer, data_10486700,
                            data_10486f80, data_10244f1c, Token, data_104866fc, data_10486f7c,
                            data_10244f0c, Token, data_104866f8, data_10486f78, data_10244dcc);

extern "C" bool fn_02fd2c24(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" bool fn_02fd2dac(void* p) { return true; }

extern "C" unsigned char data_10244f7c[];

extern "C" void* fn_02fd2db4() { return data_10244f7c; }
