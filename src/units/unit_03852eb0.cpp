#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/ghs_intrinsics.h"

extern "C" void fn_0384c818(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0384c82c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0384c840(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0384c914(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0384c9fc(void*, void*, void*) {}

extern "C" unsigned data_10580d04;

extern "C" float data_10580d08;

extern "C" float data_10580d0c;

extern "C" unsigned data_10580d10;

extern "C" const float data_103276f0;

extern "C" const float data_103276f4;

extern "C" void fn_03852eb0() {
    data_10580d04 = 0;
    data_10580d08 = data_103276f0;
    data_10580d0c = data_103276f4;
    data_10580d10 = 0x8004efu;
}

extern "C" void fn_03852ef0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" const unsigned char data_10263910;

namespace {
struct Context {
    void* payload;
    const void* dispatch;
};
} // namespace

extern "C" void* fn_03852f04(void* memory, void* payload) {
    __schedule_barrier();
    if (!memory) {
        memory = fn_0308e578(sizeof(Context));
        if (!memory)
            return memory;
    }
    Context* context = static_cast<Context*>(memory);
    context->payload = payload;
    context->dispatch = &data_10263910;
    return memory;
}

extern "C" bool fn_03853110(const SafeString* self, const SafeString* other) {
    safe_string_assure_termination(self);
    if (safe_string_cstr(self) == safe_string_cstr(other))
        return true;
    for (int i = 0; i <= 0x80000; i++) {
        if (self->string[i] != other->string[i])
            return false;
        if (self->string[i] == (char)data_10263a00[0])
            return true;
    }
    return false;
}

extern "C" bool fn_03853244(void* object, int value) {
    int* field = (int*)((char*)object + 0);
    int bits = *field & value;
    return bits != 0;
}

extern "C" void fn_03853258(void* p, unsigned i) { *(unsigned*)((char*)p + 0) |= 1u << i; }

extern "C" void fn_038532a0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned char* fn_038532b4(unsigned char* object) { return object + 12; }

extern "C" unsigned char* fn_038532bc(unsigned char* object) { return object + 12; }

extern "C" BufferedSafeString* fn_03853398(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0385346c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03853480(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03853554(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03853628(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned char* fn_0385363c(unsigned char* base, unsigned index) {
    if (index < 25) {
        return base + index * 4;
    }
    return base;
}

extern "C" void* fn_0385375c(void* p, unsigned i) {
    char* base = *(char**)((char*)p + 4);
    if (i < *(unsigned*)((char*)p + 0))
        base += i * 4;
    return base;
}
