#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_034dbdb0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_034dbdc4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_034dbe98(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_034dbf6c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

namespace {
struct LinkActiveTarget {
    char unknown_0[0x60];
    unsigned char active;
    char unknown_61[0x57];
    char link[1];
};
} // namespace

extern "C" void fn_03205fbc(int, int);

extern "C" void fn_034dbf80(void*);

extern "C" int data_1046d5b0;

extern "C" void fn_034dc010(void* self) {
    LinkActiveTarget* object = static_cast<LinkActiveTarget*>(self);
    if (object->active != 0) {
        fn_03205fbc(data_1046d5b0, (int)object->link);
        fn_034dbf80(self);
        object->active = 0;
    }
}

extern "C" unsigned char fn_034dc5d0(void* p) { return *((unsigned char*)p + 97); }

extern "C" int data_1046fef4;

extern "C" void fn_034dc90c() { data_1046fef4 = 0; }

extern "C" void fn_034dc994(void* object) {
    *(unsigned char*)(*(char**)((char*)object + 108) + 153) = 1;
}
