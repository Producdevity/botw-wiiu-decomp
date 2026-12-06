#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_02b26f00(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02b26fe8(BufferedSafeString* self, const SafeString* other) {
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

typedef int s32;

extern "C" void fn_031e28f0(void*, void*);

extern "C" int data_1046d3ac;

namespace {
struct Owner {
    char unknown_0[0x16C];
    void* handle;
};

struct Pool {
    char unknown_0[0x175C4];
    void* allocator;
};
} // namespace

extern "C" void fn_02b27174(void* owner) {
    Owner* self = (Owner*)owner;
    void* handle = self->handle;

    if ((handle != 0) && (data_1046d3ac != 0)) {
        void* allocator = ((Pool*)data_1046d3ac)->allocator;
        if (allocator != 0) {
            fn_031e28f0(allocator, handle);
            self->handle = 0;
        }
    }
}

extern "C" void fn_02b27174(void* arg0);

extern "C" void fn_031e083c(void*, int, int);

namespace {
struct ValuePairTarget {
    char unknown_0[364];
    int value_16c;
    int value_170;
};
} // namespace

extern "C" void fn_02b272a0(void* object, int first, int second) {
    if (static_cast<ValuePairTarget*>(object)->value_16c != 0) {
        fn_02b27174(object);
    }
    fn_031e083c(object, first, second);
    static_cast<ValuePairTarget*>(object)->value_170 = first;
}
