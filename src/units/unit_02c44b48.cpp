#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"

extern "C" bool fn_02c42950(void* p) { return true; }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02c4295c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02c42a30(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02c42b04(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02c44ae8(void* p) { return true; }

typedef int s32;

typedef unsigned int u32;

extern "C" void fn_0340afac(void*, int, int);

extern "C" void fn_0364b890(void*);

extern "C" void* data_1046f428;

extern "C" void* data_1047be88;

namespace {
struct Slot {
    char unknown_0[0x18];
    void* resource;
};

struct Manager {
    char unknown_0[0x45C];
    u32 count;
    char unknown_460[4];
    Slot* slots;
};

struct ResourceSizeSource {
    char unknown_0[0x128];
    s32 width;
    s32 height;
};
} // namespace

extern "C" void fn_02c44af0(void* object) {
    void* resource;

    fn_0340afac(data_1046f428, static_cast<ResourceSizeSource*>(object)->width,
                static_cast<ResourceSizeSource*>(object)->height);
    resource = 0;
    if (((Manager*)data_1047be88)->count > 6U) {
        resource = ((Manager*)data_1047be88)->slots->resource;
    }
    fn_0364b890(resource);
}

extern "C" void fn_02c44de8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_02c44dfc(void* p) { return 2; }

extern "C" BufferedSafeString* fn_02c44ed8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02c44fac(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02c450a8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02c4517c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
