#include "botw/ranged_handle.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" int fn_024fdf3c(void* p) { return 13; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_024fdf48(void* storage) {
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

struct Opaque_024fe0cc {
    unsigned char unknown_00[572];
    RangedHandle handle;
};

extern "C" void fn_02500818(void* object, int flags);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_024fe0cc(Opaque_024fe0cc* self, unsigned flags) {
    if (self) {
        self->handle.release();
        fn_02500818(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" unsigned char data_100d0b10[];

extern "C" unsigned char data_100d0b1c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02500a94(void*);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_024fe15c(void* self) {
    SafeString key;
    if (true) {
        fn_02500a94(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100d0b10;
        fn_030e9aa8(self, (char*)self + 556, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100d0b1c;
    }
    fn_030e9aa8(self, (char*)self + 564, &key);
}

extern "C" bool fn_024fee74(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024fee80(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024fee8c(void* p) { return false; }

extern "C" bool fn_024fee94(void* p) { return false; }

extern "C" bool fn_024fee9c(void* p) { return true; }

extern "C" bool fn_024feea4(void* p) { return false; }

extern "C" bool fn_024feeac(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_024feec4(const void* object) {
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

extern "C" void* fn_024feecc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_024feeec(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024feef4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_024fef00(void* storage) {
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

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048b4c0, data_1048b4c4, data_100d08d0, Pointer,
                            data_1048b480, data_1048b484, data_100d08c0, Pointer, data_104892c8,
                            data_1048b1fc, data_100d0880, Token, data_10485ed8, data_10486e88,
                            data_100d0870, Token, data_10485ed0, data_10486d38, data_100d0860);

extern "C" bool fn_024ff0ac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
