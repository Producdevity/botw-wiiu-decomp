#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_030f2a84(void* object, unsigned flags) {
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

extern "C" void* fn_030f2a98(void* storage) {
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

extern "C" void fn_030fe29c(void* object, unsigned flags) {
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

extern "C" void* fn_030fe2b0(void* memory, void* payload) {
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

extern "C" bool fn_030fe4bc(const SafeString* self, const SafeString* other) {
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

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" int fn_030fe5a4(BufferedSafeString* self, const SafeString* source, int copyLength) {
    char* destination = self->string;
    const char* text = safe_string_cstr(source);
    if (destination == text)
        return 0;
    if (copyLength < 0)
        copyLength = safe_string_length(source);
    int size = self->size;
    if (copyLength >= size)
        copyLength = size - 1;
    fn_0434bff8((int)destination, (int)text, copyLength, 0);
    destination[copyLength] = data_10263a00[0];
    return copyLength;
}

extern "C" void* fn_030fe6b0(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

extern "C" void fn_030fe80c(float* output, const float* input) {
    output[0] = input[0];
    output[1] = input[1];
    output[2] = input[2];
}

extern "C" void fn_03c6fe08(int, int, int);

extern "C" void fn_030fe888(int value, int index) { fn_03c6fe08(index, value, value); }

extern "C" bool fn_030fe980(void* p, unsigned i) {
    unsigned char bit = 1u << i;
    unsigned char v = *(unsigned char*)p;
    return (v & bit) != 0;
}

extern "C" void fn_030fe9a0(unsigned short* flags, int bit) {
    unsigned short mask = 1;
    unsigned short value = *flags;
    mask <<= bit;
    value |= mask;
    *flags = value;
}

extern "C" bool fn_030fe9d0(void* p, unsigned i) {
    unsigned short bit = 1u << i;
    unsigned short v = *(unsigned short*)p;
    return (v & bit) != 0;
}

namespace {
struct InferredObject {
    unsigned int value;
};
} // namespace

extern "C" void fn_030fea10(InferredObject* object, unsigned int bits) {
    object->value = static_cast<unsigned int>(object->value & ~bits);
}

extern "C" bool fn_030fea44(void* object, int value) {
    int* field = (int*)object;
    int bits = *field & value;
    return bits != 0;
}

extern "C" void fn_030fea58(void* p, const float* q, const float* r) {
    float* o = (float*)p;
    o[0] = q[0];
    o[1] = q[1];
    o[2] = q[2];
    *(float*)((char*)p + 12) = r[0];
    *(float*)((char*)p + 16) = r[1];
    *(float*)((char*)p + 20) = r[2];
}

extern "C" void fn_030feb3c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_030feb50(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_030fec24(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_030fecf8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_030fedf4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_030feec8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned char* fn_030feedc(unsigned char* base, unsigned index) {
    if (index < 26) {
        return base + index * 4;
    }
    return base;
}

extern "C" void fn_030ff380(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

namespace {
struct Record {
    unsigned char storage[332];
};
} // namespace

extern "C" Record* fn_030ff3bc(Record* records, unsigned index) {
    if (index >= 512u)
        return records;
    return records + index;
}

extern "C" unsigned char* fn_030ff490(unsigned char* base, unsigned index) {
    if (index < 64) {
        return base + index * 32;
    }
    return base;
}

extern "C" BufferedSafeString* fn_030ff4a4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_030ff578(BufferedSafeString* self, const SafeString* other) {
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
