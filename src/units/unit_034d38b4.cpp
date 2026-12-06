#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_tag_query.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_034ce564(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_034ce578(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_034ce64c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_034ce720(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct ZeroedWord {
    unsigned value;
};
} // namespace

extern "C" void* fn_034cecbc(void* storage) {
    if (!storage) {
        storage = fn_0308e578(sizeof(ZeroedWord));
        if (!storage)
            return storage;
    }
    static_cast<ZeroedWord*>(storage)->value = 0;
    return storage;
}

extern "C" void fn_03800088(void*, void*, void*, void*, void*, void*, void*);

extern "C" char* data_1047c3d8;

extern "C" void fn_034cecf8(void* first, void* second, void* third, void* fourth, void* fifth,
                            void* sixth) {
    fn_03800088(data_1047c3d8, first, second, third, fourth, fifth, sixth);
}

extern "C" void fn_034ceea0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_034cf37c(void* storage) {
    if (!storage) {
        storage = fn_0308e578(sizeof(ZeroedWord));
        if (!storage)
            return storage;
    }
    static_cast<ZeroedWord*>(storage)->value = 0;
    return storage;
}

extern "C" void fn_034cf3b8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_034d0138(float* output, const float* input) {
    output[2] = input[0];
    output[3] = input[1];
    output[4] = input[2];
}

extern "C" void fn_034d0154(float* output, const float* input) {
    output[5] = input[0];
    output[6] = input[1];
    output[7] = input[2];
}

extern "C" void fn_034d0288(float* output, const float* input) {
    output[8] = input[0];
    output[9] = input[1];
    output[10] = input[2];
    output[11] = input[3];
}

extern "C" void fn_034d117c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_034d156c(void*, void*, void*, void*, int) {}

extern "C" void* fn_0308e578(unsigned);

extern "C" void fn_034d1090(void*, void*, void*, void*);

extern "C" unsigned char data_102cd310[];

namespace {
struct TableValueInitTarget {
    char unknown_0[0x3C];
    const void* table;
    int value_40;
};
} // namespace

extern "C" void* fn_034d1614(void* self, void* first, void* second, void* third) {
    if (self != 0 || (self = fn_0308e578(0x44)) != 0) {
        fn_034d1090(self, first, second, third);
        static_cast<TableValueInitTarget*>(self)->table = data_102cd310;
        static_cast<TableValueInitTarget*>(self)->value_40 = 0;
    }
    return self;
}

extern "C" unsigned data_1048657c;

extern "C" RuntimeTag data_104896f0;

extern "C" const RuntimeVTable data_102cd2a8;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102cd2a8; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104896f0;
    if (data_1048657c == 0) {
        data_1048657c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_034d1e9c(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" void fn_034d3170(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_034d3184(void* p) { return 4; }

extern "C" BufferedSafeString* fn_034d318c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_034d3260(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_034d3334(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10492644, data_10492640, data_102cd438, Pointer,
                            data_10485f08, data_1048b0d8, data_102cd428, Pointer, data_10485eec,
                            data_104868ec, data_102cd3b0, Pointer, data_10485ee8, data_10486a8c,
                            data_102cd380);

extern "C" bool fn_034d3370(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" bool fn_034d346c(void* p) { return true; }
