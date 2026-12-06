#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0312a6d0(void* object, unsigned flags);

extern "C" void fn_020954a8(void* object, unsigned flags) {
    teardown::destroy<fn_0312a6d0, 0, 0>(object, flags);
}

extern "C" char* data_104637c0;

extern "C" float fn_020956f0() { return *(float*)(data_104637c0 + 32); }

extern "C" float fn_02095828(const float* values) { return values[24]; }

extern "C" void fn_020962b0(float* values, float value) { values[24] = value; }

extern "C" void fn_03c6fe5c(void*, int);

namespace {
struct Source {
    unsigned char unknown_0[0x8C];
    unsigned char matrix[0x6C];
    float x;
    float y;
    float z;
};

struct Destination {
    unsigned char unknown_0[0xC];
    float x;
    unsigned char unknown_10[0xC];
    float y;
    unsigned char unknown_20[0xC];
    float z;
};
} // namespace

extern "C" void fn_0209a578(void* sourceObject, void* destinationObject, void* unused) {
    Source* source = static_cast<Source*>(sourceObject);
    Destination* destination = static_cast<Destination*>(destinationObject);
    fn_03c6fe5c(source->matrix, reinterpret_cast<int>(destinationObject));
    destination->x = source->x;
    destination->y = source->y;
    destination->z = source->z;
}

typedef int s32;

typedef float f32;

extern "C" const float data_10012ad8;

extern "C" f32 data_1001344c;

namespace {
struct Object {
    char unknown_0[0xA38];
    f32 input;
    char unknown_a3c[0x1F8];
    s32 state;
};
} // namespace

extern "C" void fn_0209bb5c(void* object, f32 newInput) {
    f32 previous;

    previous = ((Object*)object)->input;
    if ((previous == data_10012ad8) && (newInput > data_10012ad8)) {
        ((Object*)object)->state = 1;
    } else if ((previous == data_1001344c) && (newInput == data_10012ad8)) {
        ((Object*)object)->state = 2;
    }
    ((Object*)object)->input = newInput;
}

extern "C" void fn_032f6688(int value, int result);

extern "C" void fn_0209bbac(int value, int index) { fn_032f6688(value + 2020, index); }

extern "C" void fn_0209acfc(void* context);

extern "C" void fn_0209bd28(void* object) {
    *(int*)((char*)object + 2936) = (*(int*)((char*)object + 2936)) | 0x1000;
    fn_0209acfc(object);
}

namespace {
struct InferredObject {
    unsigned char unknown_0[2940];
    unsigned int value;
};
} // namespace

extern "C" void fn_0209bd54(InferredObject* object) { object->value |= 0x40000u; }

extern "C" void fn_034898ec(int, float*);

extern "C" void fn_0209c910(void* object, float* out) {
    fn_034898ec(*(int*)((char*)object + 2036), out);
}

extern "C" void fn_0209c964(InferredObject* object) { object->value |= 0x800000u; }

extern "C" int fn_0209da74(void* context) {
    fn_0209acfc(context);
    return true;
}

extern "C" void fn_0209f8cc(void* p) {
    *(float*)((char*)p + 2540) = data_10012ad8;
    *(float*)((char*)p + 2544) = data_10012ad8;
    *(float*)((char*)p + 2556) = data_10012ad8;
}

extern "C" bool fn_020a8700(char* self) { return *(float*)(self + 3140) != *(float*)(self + 3144); }

extern "C" void fn_0209da98(void* context);

extern "C" int fn_020ab0e8(void* context) {
    fn_0209da98(context);
    return true;
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_020ae060(void* context) {
    if (!context)
        context = fn_0308e578(12);
    return context;
}

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_020ae08c(void* storage) {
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

extern "C" float data_100137a0;

extern "C" float fn_020ae0cc(float x) { return x * data_100137a0; }

extern "C" void fn_020ae0dc(float* output, const float* input) {
    output[0] = input[0];
    output[1] = input[1];
    output[2] = input[2];
}

extern "C" void fn_03c6fc8c(int, int, int);

extern "C" void fn_020ae164(int value, int index, int count) { fn_03c6fc8c(index, count, value); }

extern "C" void* fn_020ae1bc(void* context) {
    if (!context)
        context = fn_0308e578(36);
    return context;
}

extern "C" void fn_020344ec(int);

extern "C" void fn_020ae1e8(int value) { fn_020344ec(value); }

extern "C" void* fn_020ae1ec(void* context) {
    if (!context)
        context = fn_0308e578(48);
    return context;
}

extern "C" void fn_03c6fe90(void*, void*, void*);

extern "C" void fn_020ae2e4(void* object, void* argument, void* count) {
    fn_03c6fe90(argument, count, object);
}

extern "C" void fn_020ae330(const float* matrix, float* output, unsigned column) {
    const float* selected = matrix + column;
    output[0] = selected[0];
    output[1] = selected[4];
    output[2] = selected[8];
}

extern "C" void fn_020ae354(float* dst, int index, float* src) {
    dst[index] = src[0];
    dst[index + 4] = src[1];
    dst[index + 8] = src[2];
}

extern "C" void fn_020ae378(const float* input, float* output) {
    output[0] = input[3];
    output[1] = input[7];
    output[2] = input[11];
}

// Observed behavior: copy three floats into a strided column. Original types and names are unknown.
extern "C" void fn_020ae394(float* matrix, const float* vector) {
    matrix[3] = vector[0];
    matrix[7] = vector[1];
    matrix[11] = vector[2];
}

extern "C" void fn_020ae400(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_020ae4e8(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0200bfcc((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" BufferedSafeString* fn_020ae6a4(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0200bfcc((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_020ae778(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_020ae7c0(void* p) { return false; }

extern "C" float fn_020ae7cc(void* p) { return data_10012ad8; }

extern "C" bool fn_020ae7d8(void* p) { return false; }

extern "C" bool fn_020ae7e0(void* p) { return false; }

extern "C" bool fn_020ae7f0(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486de8, data_104871e0, data_10012f7c, Token,
                            data_10485e9c, data_10486518, data_10012ec4, Token, data_10485e98,
                            data_1048652c, data_10012dcc);

extern "C" bool fn_020aebc0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" unsigned fn_020aed80(void* p) { return *(unsigned*)((char*)p + 4124); }
