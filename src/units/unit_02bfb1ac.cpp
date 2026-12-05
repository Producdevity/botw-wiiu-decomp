#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02bfae88(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02bfabc0(void*, const void*);

extern "C" unsigned char data_101bd55c[];

extern "C" unsigned char data_101bd694[];

extern "C" void* fn_02bfaea0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02bfabc0(storage, a);
    *(const void**)((char*)storage + 12) = data_101bd55c;
    *(const void**)((char*)storage + 36) = data_101bd694;
    return storage;
}

extern "C" int fn_02bfaf10(void* object) {
    *(unsigned char*)((char*)object + 11) = (*(unsigned char*)((char*)object + 11)) | 4;
    return 1;
}

extern "C" void fn_02bfb294(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02bfb37c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_02bfb450(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bfb45c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02bfb468(void*) { return false; }

extern "C" bool fn_02bfb470(void*) { return false; }

extern "C" bool fn_02bfb478(void* p) { return true; }

extern "C" bool fn_02bfb480(void* p) { return false; }

extern "C" bool fn_02bfb488(void* p) { return false; }

extern "C" bool fn_02bfb490(void*) { return true; }

extern "C" void fn_02bfb498(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02bfb4a8(const void* object) {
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

extern "C" void* fn_02bfb4b0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02bfb4d0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02bfb4d8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10490164, data_1049063c, data_101bd508, Pointer,
                            data_10490160, data_10490638, data_101bd4f8, Pointer, data_10485ed8,
                            data_10486e88, data_101bd480, Pointer, data_10485ed0, data_10486d38,
                            data_101bd470);

extern "C" bool fn_02bfb4f0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
