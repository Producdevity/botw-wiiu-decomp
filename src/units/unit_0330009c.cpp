#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" bool fn_032f5b7c(void* p) { return false; }

extern "C" void fn_032f5b88(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_032f8c34(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

namespace {
struct FlagSetTarget {
    char unknown_0[0x21];
    unsigned char flag;
};
} // namespace

extern "C" void fn_032ffb5c(void* object) {
    if (static_cast<FlagSetTarget*>(object)->flag == 0) {
        static_cast<FlagSetTarget*>(object)->flag = 1;
    }
}

namespace {
struct InferredObject {
    unsigned char unknown_0[54];
    unsigned short value;
};
} // namespace

extern "C" void fn_032ffb74(InferredObject* object) { object->value |= 0x20u; }

struct Opaque_0330008c {
    unsigned char unknown_0[54];
    unsigned short value;
};

extern "C" void fn_0330008c(Opaque_0330008c* object) { object->value |= 0x80u; }

extern "C" bool fn_03300178(const SafeString* self, const SafeString* other) {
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

extern "C" bool fn_03300260(void* object, int value) {
    unsigned short* field = (unsigned short*)object;
    unsigned short bits = (*field & value) != 0;
    return bits;
}

extern "C" bool fn_03300274(void* object, int value) {
    unsigned short* flags = (unsigned short*)object;
    unsigned short bits = *flags;
    return (bits & value) == 0;
}

extern "C" void fn_03300288(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0330029c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03300370(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03300444(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

namespace {
struct Record {
    unsigned char storage[220];
};
} // namespace

extern "C" Record* fn_03300458(Record* records, unsigned index) {
    if (index >= 6u)
        return records;
    return records + index;
}

extern "C" unsigned char* fn_0330046c(unsigned char* base, unsigned index) {
    if (index < 5) {
        return base + index * 44;
    }
    return base;
}

extern "C" void fn_033005c8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_033005dc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_033006c0(int value, int index) { return value + (index << 3); }

extern "C" BufferedSafeString* fn_033006cc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_033007a0(BufferedSafeString* self, const SafeString* other) {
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
