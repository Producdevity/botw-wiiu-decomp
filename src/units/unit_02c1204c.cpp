#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_02c10f74(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02c10f88(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02c1105c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02c11130(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02c1128c(int a0) {}

extern "C" void fn_02c114b8(float* output, const float* input) {
    output[0] = input[0];
    output[1] = input[1];
    output[2] = input[2];
    output[3] = input[3];
    output[4] = input[4];
}

extern "C" void fn_02c156c4(void*);

extern "C" void fn_02c15cbc(void*);

extern "C" void fn_02c1c560(void*);

namespace {
struct Owner {
    char unknown_0[8];
    void* first;
    void* second;
    void* third;
};
} // namespace

extern "C" void fn_02c11c7c(void* object) {
    void* first = ((Owner*)object)->first;
    if (first != 0) {
        fn_02c1c560(first);
    }
    void* second = ((Owner*)object)->second;
    if (second != 0) {
        fn_02c15cbc(second);
    }
    void* third = ((Owner*)object)->third;
    if (third != 0) {
        fn_02c156c4(third);
    }
}

extern "C" void fn_02c15754(void*, void*, void*);

extern "C" void fn_02c15a74(void*, void*, void*);

extern "C" void fn_02c15cbc(void*);

extern "C" void fn_02c1c560(void*);

namespace {
struct VTable {
    char unknown_0[0x14];
    int (*method)(void*, void*);
};

struct Target {
    char unknown_0[0x1E4];
    VTable* vtable;
};

struct TargetTripleOwner {
    void* context;
    char unknown_4[4];
    Target* second;
    Target* first;
    Target* third;
    char data_14[8];
    char data_1C[8];
};
} // namespace

extern "C" void fn_02c11cd4(void* self) {
    Target* first = static_cast<TargetTripleOwner*>(self)->first;
    if (first != 0) {
        fn_02c15cbc(first);
        Target* current = static_cast<TargetTripleOwner*>(self)->first;
        current->vtable->method(current, static_cast<TargetTripleOwner*>(self)->context);
    }
    Target* second = static_cast<TargetTripleOwner*>(self)->second;
    if (second != 0) {
        fn_02c1c560(second);
        Target* current = static_cast<TargetTripleOwner*>(self)->second;
        current->vtable->method(current, static_cast<TargetTripleOwner*>(self)->context);
    }
    Target* third = static_cast<TargetTripleOwner*>(self)->third;
    if (third != 0) {
        fn_02c156c4(static_cast<TargetTripleOwner*>(self)->third);
        fn_02c15a74(static_cast<TargetTripleOwner*>(self)->third,
                    static_cast<TargetTripleOwner*>(self)->data_1C,
                    static_cast<TargetTripleOwner*>(self)->context);
        fn_02c15754(static_cast<TargetTripleOwner*>(self)->third,
                    static_cast<TargetTripleOwner*>(self)->data_14,
                    static_cast<TargetTripleOwner*>(self)->context);
    }
}

struct Opaque_02c11f30_State {
    unsigned char unknown_0[480];
    int value;
};

struct Opaque_02c11f30 {
    unsigned char unknown_0[12];
    const Opaque_02c11f30_State* state;
};

extern "C" bool fn_02c11f30(const Opaque_02c11f30* object) {
    return object->state != 0 && object->state->value > 0;
}

extern "C" unsigned data_10510060;

extern "C" float data_10510064;

extern "C" float data_10510068;

extern "C" unsigned data_1051006c;

extern "C" const float data_101c0230;

extern "C" const float data_101c0234;

extern "C" void fn_02c1204c() {
    data_10510060 = 0;
    data_10510064 = data_101c0230;
    data_10510068 = data_101c0234;
    data_1051006c = 0x8004efu;
}
