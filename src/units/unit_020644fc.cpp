#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" int fn_0205940c(void* p) { return *reinterpret_cast<int*>(static_cast<char*>(p) + 228); }

extern "C" const float data_10462e68;

extern "C" bool fn_0205e168(char* self, char* other) {
    return *(float*)(other + 4) < data_10462e68;
}

namespace {
struct InferredObject {
    unsigned char unknown_0[128];
    unsigned int value;
};
} // namespace

extern "C" void fn_0205e414(InferredObject* object) { object->value |= 0x80u; }

extern "C" void fn_0205e424(InferredObject* object) {
    object->value = (static_cast<unsigned int>(object->value) & 0xffffff7fu);
}

extern "C" void fn_020644ec(void* object) {
    *(int*)((char*)object + 316) = (*(int*)((char*)object + 316)) | 1;
}

extern "C" const float data_1000a310;

extern "C" float fn_0206499c(void* p) { return data_1000a310; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_020649a8(void* context) {
    if (!context)
        context = fn_0308e578(12);
    return context;
}

extern "C" void fn_02064a84(unsigned* output, const unsigned* input) {
    const unsigned input_0 = input[0];
    output[0] = input_0;
    const unsigned input_4 = input[1];
    output[1] = input_4;
    const unsigned input_8 = input[2];
    output[2] = input_8;
}

extern "C" void fn_03c6fe08(int, int, int);

extern "C" void fn_02064aa0(int value, int index, int count) { fn_03c6fe08(index, count, value); }

extern "C" void fn_03c6fc8c(int, int, int);

extern "C" void fn_02064b44(int value, int index, int count) { fn_03c6fc8c(index, count, value); }

extern "C" unsigned* fn_02064ca4(unsigned* context, unsigned value1) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(4));
    if (context) {
        context[0] = value1;
    }
    return context;
}

extern "C" bool fn_02064ce8(void* object, int value) {
    int* field = (int*)((char*)object + 0);
    int bits = *field & value;
    return bits != 0;
}

extern "C" void* fn_02064d18(void* context) {
    if (!context)
        context = fn_0308e578(48);
    return context;
}

extern "C" void fn_03c6fe90(void*, void*, void*);

extern "C" void fn_02064d44(void* object, void* argument, void* count) {
    fn_03c6fe90(argument, count, object);
}

extern "C" void fn_02064d5c(float* dst, int index, float* src) {
    dst[index] = src[0];
    dst[index + 4] = src[1];
    dst[index + 8] = src[2];
}

// Observed behavior: copy three floats into a strided column. Original types and names are unknown.
extern "C" void fn_02064d80(float* matrix, const float* vector) {
    matrix[3] = vector[0];
    matrix[7] = vector[1];
    matrix[11] = vector[2];
}

extern "C" void fn_02064e44(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_02064e58(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02064f2c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02065184(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02065308(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0206531c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_020654a0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_020654b4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_020654dc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_020655b0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02065698(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0206576c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" int fn_020658f8(void* p) { return *reinterpret_cast<int*>(static_cast<char*>(p) + 276); }

extern "C" void* fn_02065900(void* p, unsigned i) {
    char* base = *(char**)((char*)p + 4);
    if (i < *(unsigned*)((char*)p + 0))
        base += i * 152;
    return base;
}

extern "C" int fn_0206591c() { return 4; }

extern "C" void* fn_02065924(void* p, unsigned i) {
    char* base = *(char**)((char*)p + 4);
    if (i < *(unsigned*)((char*)p + 0))
        base += i * 152;
    return base;
}

extern "C" void fn_02065940(int a0, int a1, int a2) {}

extern "C" unsigned char* fn_020659a8(unsigned char* base, unsigned index) {
    if (index < 8) {
        return base + index * 4;
    }
    return base;
}

extern "C" unsigned char* fn_020659bc(unsigned char* base, unsigned index) {
    if (index < 4) {
        return base + index * 4;
    }
    return base;
}

namespace {
struct Record {
    unsigned char unknown_0[48];
};
} // namespace

extern "C" Record* fn_020659d0(Record* records, unsigned index) {
    if (index >= 4u)
        return records;
    return records + index;
}

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_020659e4(const unsigned* value) { return *value; }

extern "C" void* fn_020659ec(void* p, unsigned i) {
    char* base = *(char**)((char*)p + 4);
    if (i < *(unsigned*)((char*)p + 0))
        base += i * 36;
    return base;
}
