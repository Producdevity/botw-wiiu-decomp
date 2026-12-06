#include "botw/safe_string.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_10159c54[];

extern "C" unsigned char data_10159c6c[];

extern "C" unsigned char data_10159c80[];

extern "C" unsigned char data_10159c98[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_028c65a8(void*);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

struct Fn028d766cSelf {
    unsigned char unknown_0[144];
    void* params[4];
};

extern "C" void fn_028d766c(Fn028d766cSelf* self) {
    SafeString key;
    SafeString* k = &key;
    fn_028c65a8(self);
    key.vtable = &data_10263910;
    key.string = (const char*)data_10159c54;
    if (true) {
        fn_030e9b44(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10159c6c;
    }
    if (true) {
        fn_030e9b44(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10159c80;
    }
    if (true) {
        fn_030e9b44(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10159c98;
    }
    fn_030e9b44(self, &self->params[3], k);
}

extern "C" void fn_028d7b34(float* output, const float* input) {
    output[0] = input[0];
    output[1] = input[1];
    output[2] = input[2];
}

extern "C" void fn_03c6fe08(int, int, int);

extern "C" void fn_028d7bb4(int value, int index) { fn_03c6fe08(index, value, value); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_028d7d60(void* context) {
    if (!context)
        context = fn_0308e578(16);
    return context;
}

extern "C" void fn_028d7d8c(float* output, const float* input) {
    output[0] = input[0];
    output[1] = input[1];
    output[2] = input[2];
    output[3] = input[3];
}

extern "C" void fn_03c7012c(int, int, int);

extern "C" void fn_028d7e50(int value, int index, int count) { fn_03c7012c(index, count, value); }

extern "C" void* fn_028d80b8(void* context) {
    if (!context)
        context = fn_0308e578(48);
    return context;
}

extern "C" void fn_028d81fc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_028d8210(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_028d8224(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_028d82f8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_028d83cc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_028d84b4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_028d8588(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028d8594(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028d85a0(void* p) { return false; }

extern "C" bool fn_028d85a8(void* p) { return true; }

extern "C" bool fn_028d85b0(void* p) { return false; }

extern "C" bool fn_028d85b8(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_028d85cc(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

namespace {
struct PointerArray {
    unsigned int count;
    void* const* entries;
    bool contains(unsigned int index) const {
        return static_cast<unsigned int>(index) < static_cast<unsigned int>(count);
    }
};

struct ObjectFields {
    unsigned char unknown_0[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_028d85d4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028d85f4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028d85fc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_028d8608(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048db74, data_1048db70, data_101599d8, Pointer,
                            data_1048dae0, data_1048dae4, data_101599c8, Pointer, data_10485ed8,
                            data_10486e88, data_101599b8, Pointer, data_10485ed0, data_10486d38,
                            data_101599a8);

extern "C" bool fn_028d8610(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
