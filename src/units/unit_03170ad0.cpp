#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_0316e878(void* storage) {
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
struct InferredObject {
    unsigned char padding_0[4];
    unsigned int value;
};
} // namespace

extern "C" unsigned int fn_0316eb88(const InferredObject* object) { return object->value + 12u; }

namespace {
struct Source {
    unsigned char padding_0[0x34];
    unsigned char value;
};

struct Object {
    unsigned char padding_0[4];
    Source* source;
    unsigned char padding_8[0x3C];
    unsigned char value;
};
} // namespace

extern "C" void fn_0316fea8(void* self) {
    Object* object = static_cast<Object*>(self);
    Source* source = object->source;
    if (source != 0) {
        object->value = source->value;
    }
}

extern "C" int fn_0316ff40(void* object) {
    return *(int*)(*(char**)(*(char**)((char*)object + 4) + 84) + 576);
}

extern "C" float fn_04210d48(float);

extern "C" float data_1028aaa4;

extern "C" float data_1028aaa8;

extern "C" float data_1028ab30;

extern "C" float data_1028ab34;

extern "C" float fn_031703dc(void* self, float value) {
    float scaled;
    scaled = (fn_04210d48(value) + data_1028aaa8) * data_1028aaa4;
    return scaled * data_1028ab30 + data_1028ab34;
}

extern "C" void fn_03170798(void* p, unsigned v) { *(unsigned*)((char*)p + 32) = v; }

extern "C" void fn_031707cc(void* p) { *((unsigned char*)p + 68) = 1; }

extern "C" void fn_031707d8(void* p) { *((unsigned char*)p + 68) = 0; }

extern "C" void fn_031707e4(void* p, unsigned char v) { *((unsigned char*)p + 68) = v; }

extern "C" void fn_031707ec(unsigned* values, unsigned value) {
    if (value < 3)
        values[16] = value;
}

extern "C" void fn_03170938(void* p, unsigned v) { *(unsigned*)((char*)p + 28) = v; }

extern "C" unsigned fn_03170940(void* p) { return *(unsigned*)((char*)p + 60); }

extern "C" bool fn_03170968(void* object, int mask) {
    int flags = *(int*)((char*)object + 60);
    return (flags & mask) != 0;
}

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_0317097c(const unsigned* value) { return *value; }

extern "C" int fn_03170984(void* object) {
    return *(int*)(*(char**)(*(char**)((char*)object + 4) + 84) + 580);
}

extern "C" {
extern float data_1028ab44;
}

extern "C" float fn_031709cc(void) { return data_1028ab44; }

extern "C" void fn_03170b94(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03170ba8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03170c7c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03170d50(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03170d64(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03170d78(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03170e4c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_031710a4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
