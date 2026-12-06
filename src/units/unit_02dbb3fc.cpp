#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

typedef int s32;

extern "C" void fn_02db75ec(void*, void*);

extern "C" unsigned int fn_030c5d30(const char*);

namespace {
struct Vtable {
    char unknown_0[0x1C];
    s32 (*slot_1c)(void*);
};
struct Source {
    const char* name;
    Vtable* vtable;
};
} // namespace

extern "C" void fn_02db7634(void* object, void* source) {
    Vtable* vtable = ((Source*)source)->vtable;
    vtable->slot_1c(source);
    fn_02db75ec(object, (void*)fn_030c5d30(((Source*)source)->name));
}

extern "C" void fn_02db9f78(int value, int result);

extern "C" void fn_02dbb350(int value, int index) { fn_02db9f78(value + 708, index); }

extern "C" void fn_02dbb884(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02dbb898(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02dbb994(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02dbba68(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02dbbbb4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02dbbc88(BufferedSafeString* self, const SafeString* other) {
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
