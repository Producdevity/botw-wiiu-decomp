#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02dc0ac8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02dc0b9c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02dc0bb0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_02dc0bc4() { return 1; }

extern "C" BufferedSafeString* fn_02dc0bcc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02dc0ca0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02dc0d74(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02dc0d88(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_031b8c48(void*, void*);

extern "C" unsigned char data_101eb420[];

extern "C" void fn_02dc0e44(void* self, int flags) {
    unsigned char* vtable = data_101eb420;
    if (self != 0) {
        *(unsigned char**)((char*)self + 1036) = vtable;
        fn_031b8c48(self, 0);
        if (flags & 1)
            fn_0308e6d0(self);
    }
}

extern "C" void fn_02dc0ea4(void*, void*, void*);

extern "C" void fn_031b8de0(void*, void*, void*);

namespace {
struct Source {
    char padding_0[0x1C];
    void* value_1c;
};
} // namespace

extern "C" void fn_02dc1558(void* object, void* source, void* arg) {
    fn_031b8de0(object, source, arg);
    fn_02dc0ea4(object, ((Source*)source)->value_1c, arg);
}

extern "C" void fn_031b9154(void*, void*, void*);

extern "C" void fn_02dc15ac(void* object, void* other, void* extra) {
    fn_031b9154(object, other, extra);
    fn_02dc0ea4(object, other, extra);
}

extern "C" void fn_02dc3acc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" const unsigned char data_10263910;

namespace {
struct Context {
    void* payload;
    const void* dispatch;
};
} // namespace

extern "C" void* fn_02dc3ae0(void* memory, void* payload) {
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

extern "C" bool fn_02dc3b30(const SafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02dc3d00(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02dc3dd4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02dc3dfc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02dc3ee4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void* fn_02dc3fb8(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_02dc3ff8(const unsigned* value) { return *value; }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_02dc4014(const unsigned* value) { return *value; }

extern "C" void fn_02dc401c(int a0) {}
