#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03bf199c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03bf1a70(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03bf3590(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03bf3664(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03bf3760(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03bf3834(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_03bf4a68() {
    unsigned long base = 0x20000;
    return (void*)(base | 2);
}

extern "C" void fn_03bf4be8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_03bf4bfc() {
    unsigned long base = 0x20000;
    return (void*)(base | 3);
}

extern "C" void fn_03bf4d7c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_03bf4d90() {
    unsigned long base = 0x20000;
    return (void*)(base | 1);
}

extern "C" void fn_03bf4f10(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_03bf4f24() {
    unsigned long base = 0x20000;
    return (void*)(base | 1);
}

extern "C" void fn_03bf50a4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" const float data_103d1b04;

extern "C" const float data_103d1b08;

extern "C" void fn_03bf560c(void* p, float v) {
    if (!(data_103d1b04 > v) && !(v > data_103d1b08))
        *(float*)((char*)p + 60) = v;
}

extern "C" void fn_03bf5634(void* p, float v) {
    if (!(data_103d1b04 > v) && !(v > data_103d1b08))
        *(float*)((char*)p + 64) = v;
}

extern "C" const float data_103d1b00;

extern "C" void fn_03bf565c(void* p, float v) {
    if (!(data_103d1b04 > v) && !(v > data_103d1b00))
        *(float*)((char*)p + 68) = v;
}

extern "C" void fn_03bf5684(void* p, float v) {
    if (!(data_103d1b04 > v) && !(v > data_103d1b00))
        *(float*)((char*)p + 72) = v;
}

extern "C" float data_103d1b0c;

extern "C" float fn_03bf572c(void* object) {
    return (*(float*)((char*)object + 60)) * data_103d1b0c;
}

extern "C" float fn_03bf5740(void* object) {
    return (*(float*)((char*)object + 64)) * data_103d1b0c;
}

extern "C" void fn_03bf5758(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03bf5848(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03bf591c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03bf59f0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_03bf61e0(void* object, int value) {
    return (*(int*)object) + ((*(int*)((char*)object + 4)) * value);
}

extern "C" int fn_03bf6334(void* object, int value) {
    return (*(int*)object) + ((*(int*)((char*)object + 4)) * value);
}

namespace {
struct InferredObject {
    unsigned int value;
};
} // namespace

extern "C" unsigned int fn_03bf63c0(const InferredObject* object) {
    return ((static_cast<unsigned int>(object->value) >> 17) & 0x3u);
}

extern "C" unsigned fn_03bf65a0(void* p) { return *(unsigned*)((char*)p + 36); }

extern "C" unsigned fn_03bf65a8(void* p) { return *(unsigned*)((char*)p + 44); }

extern "C" unsigned fn_03bf65a0(void*);

extern "C" unsigned fn_03bf65a8(void*);

extern "C" void fn_0434ac38(void*, unsigned int);

namespace {
struct SizePairFreeTarget {
    char unknown_0[0x20];
    unsigned int first_size;
    char unknown_24[4];
    unsigned int second_size;
};
} // namespace

extern "C" void fn_03bf65b0(void* self) {
    SizePairFreeTarget* object = static_cast<SizePairFreeTarget*>(self);
    void* second;

    fn_0434ac38((void*)fn_03bf65a0(object), object->first_size);
    second = (void*)fn_03bf65a8(object);
    if (second != 0) {
        fn_0434ac38(second, object->second_size);
    }
}

extern "C" unsigned fn_03bf6684(void* p) { return *(unsigned*)((char*)p + 12); }

extern "C" void fn_03bf66e4(void* p, unsigned v) { *(unsigned*)((char*)p + 12) = v; }

extern "C" void fn_03bf6b10(void*) {}

extern "C" void fn_03bf6b14(void*) {}

extern "C" void fn_03bf6b20(void*) {}

extern "C" void fn_03bf6b24(void*) {}

extern "C" void fn_03bf6b28(void*) {}

extern "C" void fn_03bf6b2c(void*) {}

extern "C" unsigned int fn_03bf6b34(const InferredObject* object) {
    return (static_cast<unsigned int>(object->value) & 0x1u);
}

extern "C" unsigned int fn_03bf6b40(const InferredObject* object) {
    return ((static_cast<unsigned int>(object->value) >> 1) & 0x1u);
}

extern "C" unsigned int fn_03bf6b4c(const InferredObject* object) {
    return ((static_cast<unsigned int>(object->value) >> 1) & 0x1u);
}

extern "C" unsigned int fn_03bf6b58(const InferredObject* object) {
    return ((static_cast<unsigned int>(object->value) >> 2) & 0x1u);
}

extern "C" unsigned int fn_03bf6b64(const InferredObject* object) {
    return ((static_cast<unsigned int>(object->value) >> 4) & 0x7u);
}

extern "C" unsigned int fn_03bf6b70(const InferredObject* object) {
    return ((static_cast<unsigned int>(object->value) >> 3) & 0x1u);
}

extern "C" unsigned int fn_03bf6b7c(const InferredObject* object) {
    return (static_cast<unsigned int>(object->value) & 0x7u);
}

extern "C" unsigned int fn_03bf6ba0(const InferredObject* object) {
    return ((static_cast<unsigned int>(object->value) >> 8) & 0xffu);
}

extern "C" void fn_03bf6bf4(void*) {}
