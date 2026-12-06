#include "botw/safe_string.h"
#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_100cf2d0[];

extern "C" unsigned char data_100cf2e4[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_025e83dc(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_024f6a10(void* self) {
    SafeString key;
    if (true) {
        fn_025e83dc(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100cf2d0;
        fn_030e9be0(self, (char*)self + 308, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100cf2e4;
    }
    fn_030e9b44(self, (char*)self + 304, &key);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_024f7844(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_024f7918(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_024f792c(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_024f7aa0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024f7aac(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024f7ab8(void* p) { return false; }

extern "C" bool fn_024f7ac0(void* p) { return false; }

extern "C" bool fn_024f7ac8(void* p) { return true; }

extern "C" bool fn_024f7ad0(void* p) { return false; }

extern "C" bool fn_024f7ad8(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_024f7c3c(const void* object) {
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

extern "C" void* fn_024f7c44(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_024f7c64(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024f7c6c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b438, data_1048b43c, data_100cf170, Pointer,
                            data_104892c8, data_1048b1fc, data_100cf108, Pointer, data_10485ed8,
                            data_10486e88, data_100cf0f8, Pointer, data_10485ed0, data_10486d38,
                            data_100cf080);

extern "C" bool fn_024f7de4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" bool fn_024f7ee0(void* p) { return false; }
