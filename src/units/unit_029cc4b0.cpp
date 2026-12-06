#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_029cc150(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_029cc238(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_029cc30c(void* p) { return false; }

extern "C" bool fn_029cc314(void* p) { return false; }

extern "C" bool fn_029cc31c(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_029ca99c(void*, const void*);

extern "C" unsigned char data_1017ed20[];

extern "C" void* fn_029cc328(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_029ca99c(storage, a);
    *(const void**)((char*)storage + 16) = data_1017ed20;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_029caa3c(void* object, unsigned flags);

extern "C" void fn_029cc394(void* object, unsigned flags) {
    teardown::destroy<fn_029caa3c, 0, 0>(object, flags);
}

namespace {
struct Vtable {
    char unknown_0[0x1C];
    void (*method_1c)(void*);
};

struct FlaggedVtableValueSource {
    void* owner;
    char unknown_4[0x14];
    int value_18;
    Vtable* vtable;
    unsigned char* flag_20;
};
} // namespace

extern "C" void fn_0383e968(void* owner, int value, int a, int b);

extern "C" void fn_029cc450(void* object) {
    if (*static_cast<FlaggedVtableValueSource*>(object)->flag_20 != 0) {
        static_cast<FlaggedVtableValueSource*>(object)->vtable->method_1c(
            &static_cast<FlaggedVtableValueSource*>(object)->value_18);
        fn_0383e968(static_cast<FlaggedVtableValueSource*>(object)->owner,
                    static_cast<FlaggedVtableValueSource*>(object)->value_18, 2, 0);
    }
}
