#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" int fn_02fc77e4() { return 0; }

typedef int s32;

extern "C" void fn_02f27760(void*);

extern "C" void* fn_0308e578(unsigned);

namespace {
struct FirstSecondInitTarget {
    char unknown_0[0x54];
    s32 first;
    s32 second;
};
} // namespace

extern "C" void* fn_02fc7900(void* memory) {
    FirstSecondInitTarget* object = static_cast<FirstSecondInitTarget*>(memory);

    if ((object != 0) ||
        (object = static_cast<FirstSecondInitTarget*>(fn_0308e578(0x5CU)), ((object == 0) == 0))) {
        fn_02f27760(object);
        object->first = 0;
        object->second = -1;
    }
    return object;
}

extern "C" unsigned char fn_03089fb4();

extern "C" unsigned char fn_02fc88b8() { return static_cast<unsigned char>(fn_03089fb4() ^ 1u); }

extern "C" int fn_02fc7d1c(void);

extern "C" void fn_02fc8020(void*);

extern "C" void fn_02fc828c(void*);

extern "C" void fn_02fc85a4(void*, void*);

extern "C" void fn_02fc958c(void* object) {
    fn_02fc8020(object);
    fn_02fc828c(object);
    fn_02fc85a4(object, (void*)(fn_02fc7d1c()));
}

extern "C" void fn_02fc9b68(void* object, int value) {
    *(int*)((char*)object + 7476) = value;
    *(unsigned char*)((char*)object + 7480) = 0;
}

extern "C" void fn_02fc9bfc(void* object) {
    *(int*)((char*)object + 7476) = -1;
    *(unsigned char*)((char*)object + 7480) = 1;
}

struct Holder {
    int value;
    void* const* vtable;
};

typedef void (*Action)(Holder*);

extern "C" Holder data_10542598;

extern "C" int fn_02fca464() {
    ((Action)data_10542598.vtable[7])(&data_10542598);
    return data_10542598.value;
}

extern "C" void fn_02fcbb20(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02fcbb34(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02fcbc30(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02fcbd04(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02fcbd18(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02fcbdec(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_02fcc004(void* p) { return false; }

extern "C" BufferedSafeString* fn_02fcc114(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02fcc1e8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned int fn_02fcc2f4(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_02fcc2fc(const void* owner, unsigned int index) {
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

extern "C" const void* fn_02fcc34c(const void* owner, unsigned int index) {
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

extern "C" const float data_10243c7c;

extern "C" float fn_02fcc36c(void* p) { return data_10243c7c; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1049176c, data_10491770, data_10243b14, Pointer,
                            data_10486708, data_10486fec, data_10243b04, Pointer, data_10486700,
                            data_10486f80, data_10243af4, Token, data_104866fc, data_10486f7c,
                            data_10243ae4, Token, data_104866f8, data_10486f78, data_1024396c);

extern "C" bool fn_02fcca8c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
