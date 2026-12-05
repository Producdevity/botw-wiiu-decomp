#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_024f192c(void*, const void*);

extern "C" unsigned char data_100cea54[];

extern "C" void* fn_024f2450(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(44);
        if (!storage)
            return storage;
    }
    fn_024f192c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100cea54;
    return storage;
}

extern "C" void fn_024f19cc(void* object, unsigned flags);

extern "C" void fn_024f24b4(void* object, unsigned flags) {
    teardown::destroy<fn_024f19cc, 0, 0>(object, flags);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_024f2cf0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_024f2dc4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_024f2dd8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024f2de4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024f2df0(void*) { return false; }

extern "C" bool fn_024f2df8(void*) { return false; }

extern "C" bool fn_024f2e00(void* p) { return true; }

extern "C" bool fn_024f2e08(void* p) { return false; }

extern "C" bool fn_024f2e10(void* p) { return false; }

extern "C" bool fn_024f2e18(void*) { return true; }

extern "C" void fn_024f2e20(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_024f2e30(const void* object) {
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

extern "C" void* fn_024f2e38(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_024f2e58(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024f2e60(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b450, data_1048b454, data_100ce910, Pointer,
                            data_1048b448, data_1048b44c, data_100ce900, Pointer, data_10485ed8,
                            data_10486e88, data_100ce8f0, Pointer, data_10485ed0, data_10486d38,
                            data_100ce8e0);

extern "C" bool fn_024f2e6c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
