#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" unsigned char data_1047284c[];

extern "C" void* fn_035c1eb4() { return data_1047284c; }

extern "C" void fn_035c1fac(void*, void*) {}

typedef int s32;

extern "C" void* fn_0308e578(unsigned);

extern "C" s32 data_102e9ba8;

namespace {
struct ValuePairVtableInitTarget {
    s32* vtable;
    s32 first;
    s32 second;
};
} // namespace

extern "C" void fn_035c619c(void* memory, s32 first, s32 second) {
    ValuePairVtableInitTarget* object = static_cast<ValuePairVtableInitTarget*>(memory);

    if ((object != 0) || (object = static_cast<ValuePairVtableInitTarget*>(fn_0308e578(0xCU)),
                          ((object == 0) == 0))) {
        object->second = second;
        object->first = first;
        object->vtable = &data_102e9ba8;
    }
}

extern "C" s32 data_102e9bb8;

extern "C" void fn_035c61fc(void* memory, s32 first, s32 second) {
    ValuePairVtableInitTarget* object = static_cast<ValuePairVtableInitTarget*>(memory);

    if ((object != 0) || (object = static_cast<ValuePairVtableInitTarget*>(fn_0308e578(0xCU)),
                          ((object == 0) == 0))) {
        object->second = second;
        object->first = first;
        object->vtable = &data_102e9bb8;
    }
}

extern "C" s32 data_102e9bc8;

extern "C" void fn_035c625c(void* memory, s32 first, s32 second) {
    ValuePairVtableInitTarget* object = static_cast<ValuePairVtableInitTarget*>(memory);

    if ((object != 0) || (object = static_cast<ValuePairVtableInitTarget*>(fn_0308e578(0xCU)),
                          ((object == 0) == 0))) {
        object->second = second;
        object->first = first;
        object->vtable = &data_102e9bc8;
    }
}

extern "C" s32 data_102e9be8;

extern "C" void fn_035c632c(void* memory, s32 first, s32 second) {
    ValuePairVtableInitTarget* object = static_cast<ValuePairVtableInitTarget*>(memory);

    if ((object != 0) || (object = static_cast<ValuePairVtableInitTarget*>(fn_0308e578(0xCU)),
                          ((object == 0) == 0))) {
        object->second = second;
        object->first = first;
        object->vtable = &data_102e9be8;
    }
}

extern "C" void fn_035c75a4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_035c75b8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_035c768c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_035c7760(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_035c7780(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_035c77c4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_035c784c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_035c7890(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_035c78a4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned char fn_035c7a64(void* p) { return *((unsigned char*)p + 20); }

extern "C" unsigned char fn_035c7bac(void* p) { return *((unsigned char*)p + 20); }
