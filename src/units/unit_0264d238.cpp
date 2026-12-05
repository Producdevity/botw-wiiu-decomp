#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025a0360(void*, const void*);

extern "C" unsigned char data_100ffb50[];

extern "C" void* fn_0264cc5c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(60);
        if (!storage)
            return storage;
    }
    fn_025a0360(storage, arg);
    *(const void**)((char*)storage + 12) = data_100ffb50;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0264ccc0(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0264cd14(void*, void*) { return true; }

extern "C" bool fn_0264d460(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0264d46c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0264d478(void*) { return false; }

extern "C" bool fn_0264d480(void*) { return false; }

extern "C" bool fn_0264d488(void* p) { return true; }

extern "C" bool fn_0264d490(void* p) { return false; }

extern "C" bool fn_0264d498(void* p) { return false; }

extern "C" bool fn_0264d4a0(void*) { return true; }

extern "C" void fn_0264d4a8(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0264d4b8(const void* object) {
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

extern "C" void* fn_0264d4c0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0264d4e0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0264d4e8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c1a8, data_1048c1ac, data_100ffaa0, Pointer,
                            data_1048b1d4, data_1048b1d8, data_100ffa90, Pointer, data_10485ed8,
                            data_10486e88, data_100ffa80, Pointer, data_10485ed0, data_10486d38,
                            data_100ffa70);

extern "C" bool fn_0264d4f4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
