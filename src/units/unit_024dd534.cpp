#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_100cb170;

extern "C" void* fn_024db3ec(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_024dcb4c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(168);
        if (!storage)
            return storage;
    }
    fn_024db3ec(storage, arg);
    *(const void**)((char*)storage + 12) = &data_100cb170;
    *(unsigned*)((char*)storage + 144) = 0;
    *(unsigned*)((char*)storage + 148) = 0;
    *(unsigned char*)((char*)storage + 152) = 0;
    if (!((char*)storage + 156))
        fn_0308e578(12);
    return storage;
}

extern "C" void fn_024db4c4(void* object, unsigned flags);

extern "C" void fn_024dcbd0(void* object, unsigned flags) {
    teardown::destroy<fn_024db4c4, 0, 0>(object, flags);
}

extern "C" unsigned char data_100cb12c[];

extern "C" unsigned char data_100cb144[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_024db87c(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_024dceb8(void* self) {
    SafeString key;
    if (true) {
        fn_024db87c(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100cb12c;
        fn_030e9be0(self, (char*)self + 144, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100cb144;
    }
    fn_030e9be0(self, (char*)self + 148, &key);
}

extern "C" bool fn_024dd5a8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024dd5b4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024dd5c0(void* p) { return false; }

extern "C" bool fn_024dd5c8(void* p) { return false; }

extern "C" bool fn_024dd5d0(void* p) { return true; }

extern "C" bool fn_024dd5d8(void* p) { return false; }

extern "C" bool fn_024dd5e0(void* p) { return false; }

extern "C" bool fn_024dd5e8(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_024dd600(const void* object) {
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

extern "C" void* fn_024dd608(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_024dd628(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024dd630(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048b2f4, data_1048b2f8, data_100cb110, Pointer,
                            data_1048b2f0, data_1048b2ec, data_100cb100, Pointer, data_1048b2a0,
                            data_1048b29c, data_100cb0f0, Token, data_10485ed8, data_10486e88,
                            data_100cb0e0, Token, data_10485ed0, data_10486d38, data_100cb0d0);

extern "C" bool fn_024dd63c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
