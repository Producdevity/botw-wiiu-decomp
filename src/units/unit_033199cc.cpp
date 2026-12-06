#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0330d24c(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

struct HandleSlot;

struct HandleTarget;

extern "C" bool fn_0378da58(const HandleSlot*, const HandleTarget*);

namespace {
struct HandleSlotMemberTarget {
    char unknown_0[0x10];
    char slot[1];
};
} // namespace

extern "C" int fn_03314cd4(void* object, void* target) {
    if (target != 0 && fn_0378da58(reinterpret_cast<const HandleSlot*>(
                                       static_cast<HandleSlotMemberTarget*>(object)->slot),
                                   reinterpret_cast<const HandleTarget*>(target)) != 0) {
        return 1;
    }
    return 0;
}

extern "C" bool fn_0378dacc(void*, void*);

extern "C" void fn_033153ac(int value, void* other) { fn_0378dacc((void*)(value + 16), other); }

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030bb69c(void*);

extern "C" unsigned char data_102adf78[];

extern "C" void fn_03319d80(void* self, int flags) {
    if (self != 0) {
        *(unsigned char**)((char*)self + 4) = data_102adf78;
        void* base = *(void**)self;
        fn_030bb69c(base);
        if (flags & 1)
            fn_0308e6d0(self);
    }
}

extern "C" void* fn_03319ddc(void* context) {
    if (!context)
        context = fn_0308e578(12);
    return context;
}

extern "C" void fn_03319e08(const float* input, float* output) {
    output[0] = input[3];
    output[1] = input[7];
    output[2] = input[11];
}

extern "C" void fn_0331a078(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0331a08c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0331a0a0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0331a174(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0331a248(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned char* fn_0331a428(unsigned char* base, unsigned index) {
    if (index < 13) {
        return base + index * 4;
    }
    return base;
}
