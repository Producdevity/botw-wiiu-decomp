#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/proc_accessor.h"

extern "C" void fn_02b56c90(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02b56ca4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02b56cb8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02b56ccc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02b56da0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02b56e74(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02b56e88(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02b56f5c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02b57190(void* object);

extern "C" void fn_02b573d0(ProcAccessor* accessor) { fn_02b57190((char*)accessor + 572); }

extern "C" void fn_02b573d0(ProcAccessor* accessor);

extern "C" void fn_02b573d8(ProcAccessor* accessor, unsigned flags) {
    if (accessor) {
        fn_02b573d0(accessor);
        if (flags & 1)
            fn_0308e6d0(accessor);
    }
}

extern "C" void fn_02b57428(void*, void*, void*, void*);

extern "C" void fn_02b57808(void);

extern "C" void fn_02b5794c(void);

extern "C" float data_101af6a0;

namespace {
struct TriplePointerOwner {
    char unknown_0[4];
    char flag_4;
    char flag_5;
    char unknown_6[2];
    void* first;
    char unknown_c[0x21C];
    void* second;
    void* third;
    char unknown_230[4];
    float value_234;
    float value_238;
};
} // namespace

extern "C" void fn_02b57a7c(void* self, void* first, void* second, void* third) {
    static_cast<TriplePointerOwner*>(self)->second = second;
    static_cast<TriplePointerOwner*>(self)->first = first;
    static_cast<TriplePointerOwner*>(self)->third = third;
    static_cast<TriplePointerOwner*>(self)->flag_4 = 0;
    static_cast<TriplePointerOwner*>(self)->flag_5 = 0;
    fn_02b57428(self, first, second, third);
    fn_02b57808();
    fn_02b5794c();
    static_cast<TriplePointerOwner*>(self)->value_238 = data_101af6a0;
    static_cast<TriplePointerOwner*>(self)->value_234 = data_101af6a0;
}

extern "C" void fn_02b57030(int value, int result);

extern "C" void fn_02b57ad8(int value, int index) { fn_02b57030(value + 572, index); }

extern "C" void fn_02b59960(void* object, float x) {
    *(float*)((char*)object + 568) = x;
    *(unsigned char*)((char*)object + 4) = 1;
}

extern "C" void fn_02b5a0f4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02b5a108(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02b5a130(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02b5a144(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02b5a218(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02b5a2ec(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02b5a3d4(BufferedSafeString* self, const SafeString* other) {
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
