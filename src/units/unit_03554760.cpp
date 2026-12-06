#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

typedef int s32;

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_035486b0(void*, unsigned);

extern "C" void fn_03be1738(void*);

extern "C" s32 data_102e1404;

extern "C" s32 data_102e1424;

namespace {
struct GuardedDestroyTarget {
    s32* vtable;
    s32* secondaryVtable;
    char unknown_8[0x124];
    s32 guard;
    char unknown_130[0x90];
    void* resource;
};
} // namespace

extern "C" void fn_03552348(void* object, s32 flags) {
    if (object != 0) {
        void* resource = static_cast<GuardedDestroyTarget*>(object)->resource;
        static_cast<GuardedDestroyTarget*>(object)->vtable = &data_102e1404;
        static_cast<GuardedDestroyTarget*>(object)->secondaryVtable = &data_102e1424;
        static_cast<GuardedDestroyTarget*>(object)->guard = 0xDEADCA11;
        if (resource != 0) {
            fn_03be1738(resource);
            static_cast<GuardedDestroyTarget*>(object)->resource = 0;
        }
        fn_035486b0((char*)object + 4, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

namespace {
struct State {
    char unknown_0[8];
    float value;
    char enabled;
};
} // namespace

extern "C" int data_10556238;

extern "C" void fn_03554730(float value) {
    State* state = (State*)&data_10556238;
    state->enabled = 1;
    state->value = value;
}

extern "C" void fn_035548ac(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_035548c0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_035548d4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_035549a8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03554a7c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03554c00(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03554c14(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03554c44(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03554d18(BufferedSafeString* self, const SafeString* other) {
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
