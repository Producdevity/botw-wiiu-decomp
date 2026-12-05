#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_035c7bb4(void* p) { return true; }

extern "C" bool fn_035c7bc0(void* p) { return true; }

extern "C" bool fn_035c7be8(void* p) { return true; }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_035c7dd8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_035c7eac(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_035c7f80(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_035c7f94(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_035c7fa8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_035c7fbc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_035c7fd0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

typedef int s32;

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_035d3ed4(void* object, unsigned flags);

extern "C" void fn_035c8434(void*);

extern "C" void fn_035c84f8(void* object, s32 flags) {
    if (object != 0) {
        fn_035c8434(object);
        fn_035d3ed4((char*)object + 0x1C, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_035c92e4(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" unsigned data_10558168;

extern "C" float data_1055816c;

extern "C" float data_10558170;

extern "C" unsigned data_10558174;

extern "C" const float data_102ead38;

extern "C" const float data_102ead3c;

extern "C" void fn_035c99ec() {
    data_10558168 = 0;
    data_1055816c = data_102ead38;
    data_10558170 = data_102ead3c;
    data_10558174 = 0x8004efu;
}

extern "C" bool fn_035c9a2c(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104957cc, data_104957d0, data_102eac18, Pointer,
                            data_10486418, data_1048b628, data_102eac08, Pointer, data_10486218,
                            data_1048b624, data_102eabf8, Pointer, data_10486204, data_1048b620,
                            data_102eabb8);

extern "C" bool fn_035c9a34(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_031a7810(void* object, unsigned flags);

extern "C" void fn_035c9b30(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_031a7810, 0, 0>(object, release_flags);
}

extern "C" int fn_035c9b84() { return 0; }

extern "C" unsigned char data_102eabb0[];

extern "C" void* fn_035c9b8c() { return data_102eabb0; }
