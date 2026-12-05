#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_024faf5c(void*, const void*);

extern "C" unsigned char data_100cfc7c[];

extern "C" void* fn_024f92ec(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(956);
        if (!storage)
            return storage;
    }
    fn_024faf5c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100cfc7c;
    return storage;
}

extern "C" void fn_024fb1c4(void* object, unsigned flags);

extern "C" void fn_024f9350(void* object, unsigned flags) {
    teardown::destroy<fn_024fb1c4, 0, 0>(object, flags);
}

extern "C" void fn_024f9a90(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_024f9aa4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_024f9ab8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_024f9acc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_024f9ba0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_024f9c74(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_024f9c88(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_024f9d5c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_024f9e30(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024f9e3c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024f9e48(void*) { return false; }

extern "C" bool fn_024f9e50(void*) { return false; }

extern "C" bool fn_024f9e58(void* p) { return true; }

extern "C" bool fn_024f9e60(void* p) { return false; }

extern "C" bool fn_024f9e68(void*) { return true; }

extern "C" void fn_024f9e70(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_024f9e80(const void* object) {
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
    unsigned char storage[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_024f9e88(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_024f9ea8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024f9eb0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_024f9ebc(void* p) { return true; }

extern "C" int fn_024f9f40(void* p) { return 13; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_024f9f4c, Token, data_1048b4b0, data_1048b4b4,
                            data_100cfbe0, Token, data_1048b4a8, data_1048b4ac, data_100cfbd0,
                            Pointer, data_1048b4a0, data_1048b4a4, data_100cfbc0, Token,
                            data_1048b498, data_1048b49c, data_100cfbb0, Token, data_1048b490,
                            data_1048b494, data_100cfb90, Pointer, data_10485ed8, data_10486e88,
                            data_100cfb80, Token, data_10485ed0, data_10486d38, data_100cfaa0);

extern "C" bool fn_024f9f4c(const void*, const RuntimeTag* other) {
    return RuntimeType_024f9f4c::isDerivedFrom(other);
}
