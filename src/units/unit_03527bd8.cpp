#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" bool fn_03526dac(void* p) { return true; }

extern "C" void fn_03526db8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03526dcc(void* p) { return true; }

extern "C" unsigned fn_03526dd4(void* p) { return *(unsigned*)((char*)p + 12); }

extern "C" void fn_03526ddc(void* p, unsigned v) { *(unsigned*)((char*)p + 12) = v; }

extern "C" void fn_03526de4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned fn_03526df8(void* p) { return *(unsigned*)((char*)p + 12); }

extern "C" void fn_03526e00(void* p, unsigned v) { *(unsigned*)((char*)p + 12) = v; }

extern "C" void fn_03526e08(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03526e1c(void* p) { return true; }

extern "C" unsigned fn_03526e24(void* p) { return *(unsigned*)((char*)p + 12); }

extern "C" void fn_03526e2c(void* p, unsigned v) { *(unsigned*)((char*)p + 12) = v; }

extern "C" void fn_03526e34(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned fn_03526e48(void* p) { return *(unsigned*)((char*)p + 12); }

extern "C" void fn_03526e50(void* p, unsigned v) { *(unsigned*)((char*)p + 12) = v; }

extern "C" void fn_03526e58(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned fn_03526e6c(void* p) { return *(unsigned*)((char*)p + 12); }

extern "C" void fn_03526e74(void* p, unsigned v) { *(unsigned*)((char*)p + 12) = v; }

extern "C" void fn_03526e7c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03526e90(void* p) { return true; }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03526eac(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03526f80(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03527054(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03527068(void* p) { return false; }

extern "C" bool fn_03527074(void* p) { return false; }

extern "C" bool fn_03527080(void* p) { return false; }
