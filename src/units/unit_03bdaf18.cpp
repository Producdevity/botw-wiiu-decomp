#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/proc_accessor.h"

extern "C" float fn_03bd9210(void* p) { return *(float*)((char*)p + 116); }

extern "C" float fn_03bd9218(void* object) {
    return (*(float*)((char*)object + 120)) + (*(float*)((char*)object + 132));
}

extern "C" float fn_03bd9228(void* p) { return *(float*)((char*)p + 124); }

extern "C" float fn_03bd9230(void* p) { return *(float*)((char*)p + 128); }

extern "C" void fn_03bd92c8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03bd9708(void* p, unsigned v) { *(unsigned*)((char*)p + 256) = v; }

extern "C" void fn_03bda2e8(int* values, int value) {
    if (value >= 0)
        values[66] = value;
}

extern "C" void fn_03bda2f8(void* p, float v) { *(float*)((char*)p + 268) = v; }

extern "C" void fn_03bdb324(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03bdb338(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03bdb40c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03bdb4e0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" unsigned* fn_03bdb598(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(28));
    if (context) {
        context[0] = 0;
    }
    return context;
}

extern "C" void fn_03bdb5d4(ProcAccessor* accessor);

extern "C" void fn_03bdb6b8(ProcAccessor* accessor, unsigned flags) {
    if (accessor) {
        fn_03bdb5d4(accessor);
        if (flags & 1)
            fn_0308e6d0(accessor);
    }
}
