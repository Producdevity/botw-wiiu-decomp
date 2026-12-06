#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_039416b4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_039416c8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0394179c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03941870(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

namespace {
struct Callbacks {
    char unknown_0[0x24];
    void (*finish)(void*);
};

struct Child {
    char unknown_0[0xC];
    Callbacks* callbacks;
};

struct Owner;

struct OwnerVtable {
    char unknown_0[0x1C];
    int (*notify)(void*, int);
};

struct Owner {
    char unknown_0[0x74];
    OwnerVtable* vtable;
    char unknown_78[0xC];
    Child* first;
    Child* second;
};
} // namespace

extern "C" int fn_03942768(void*);

extern "C" void fn_03942a38(void* object) {
    Owner* owner = (Owner*)object;
    Child* second = owner->second;
    Child* first = owner->first;
    fn_03942768(object);
    owner->vtable->notify(object, 3);
    second->callbacks->finish(second);
    first->callbacks->finish(first);
}

extern "C" void fn_03942abc(void*) {}
