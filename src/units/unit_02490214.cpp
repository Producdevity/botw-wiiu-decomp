#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" int fn_0248bc38() { return 0; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_0248bc40(void* storage) {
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

namespace {
struct InferredThird {
    unsigned char unknown_0[88];
    void* value;
};
struct InferredSecond {
    unsigned char unknown_0[104];
    InferredThird* inner;
};
struct InferredObject {
    unsigned char unknown_0[24];
    InferredSecond* inner;
};
} // namespace

extern "C" bool fn_0248c8f8(const void* context) {
    const InferredObject* object = static_cast<const InferredObject*>(context);
    InferredSecond* inner = object->inner;
    if (inner && inner->inner)
        return inner->inner->value != 0;
    return false;
}

extern "C" void fn_034c4a28(void*, void*);

extern "C" void fn_034ceb00(void*);

namespace {
struct Object {
    char unknown_0[0x18];
    void* first;
    char unknown_1c[4];
    void* second;
};
} // namespace

extern "C" void fn_0248f504(void* object, void* context) {
    void* first;
    void* second;

    first = ((Object*)object)->first;
    if (first != 0) {
        fn_034c4a28(context, first);
        ((Object*)object)->first = 0;
    }
    second = ((Object*)object)->second;
    if (second != 0) {
        fn_034ceb00(second);
        ((Object*)object)->second = 0;
    }
}

extern "C" void fn_02490f14(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02490f28(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02491024(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_024910f8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02491130(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02491204(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_02491300(void* p) { return false; }

extern "C" void* fn_024913a4(void* storage) {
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

extern "C" const float data_100c2c60;

extern "C" float fn_02491434(void* p) { return data_100c2c60; }
