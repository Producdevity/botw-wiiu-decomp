#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02504c2c(void*, const void*);

extern "C" unsigned char data_1013ba48[];

extern "C" void* fn_0280c978(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(120);
        if (!storage)
            return storage;
    }
    fn_02504c2c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1013ba48;
    return storage;
}

extern "C" void fn_02504de4(void* object, unsigned flags);

extern "C" void fn_0280c9dc(void* object, unsigned flags) {
    teardown::destroy<fn_02504de4, 0, 0>(object, flags);
}

extern "C" unsigned int fn_0280ca30(void* context);

extern "C" unsigned int fn_0280ccb0(void* context) { return fn_0280ca30(context) ^ 1u; }

extern "C" bool fn_0280cdb8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0280cdc4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0280cdd0(void*) { return false; }

extern "C" bool fn_0280cdd8(void*) { return false; }

extern "C" bool fn_0280cde0(void* p) { return true; }

extern "C" bool fn_0280cde8(void* p) { return false; }

extern "C" bool fn_0280cdf0(void*) { return true; }

extern "C" void fn_0280cdf8(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0280ce08(const void* object) {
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

extern "C" void* fn_0280ce10(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0280ce30(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0280ce38(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d2bc, data_1048d2b8, data_1013b9e8, Pointer,
                            data_1048b530, data_1048b534, data_1013b9d8, Pointer, data_10485ed8,
                            data_10486e88, data_1013b9c8, Pointer, data_10485ed0, data_10486d38,
                            data_1013b9b8);

extern "C" bool fn_0280ce44(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
