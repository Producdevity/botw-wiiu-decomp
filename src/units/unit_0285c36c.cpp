#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02862d5c(void*, const void*);

extern "C" unsigned char data_10147df4[];

extern "C" void* fn_0285c1c8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(44);
        if (!storage)
            return storage;
    }
    fn_02862d5c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10147df4;
    return storage;
}

extern "C" void fn_02862dd4(void* object, unsigned flags);

extern "C" void fn_0285c22c(void* object, unsigned flags) {
    teardown::destroy<fn_02862dd4, 0, 0>(object, flags);
}

extern "C" bool fn_0285c3c0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0285c3cc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0285c3d8(void* p) { return false; }

extern "C" bool fn_0285c3e0(void* p) { return false; }

extern "C" bool fn_0285c3e8(void* p) { return true; }

extern "C" bool fn_0285c3f0(void* p) { return false; }

extern "C" bool fn_0285c3f8(void* p) { return false; }

extern "C" bool fn_0285c400(void* p) { return true; }

extern "C" unsigned fn_0285c418(void* p) { return *(unsigned*)((char*)p + 24); }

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

extern "C" void* fn_0285c420(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0285c440(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d720, data_1048d724, data_10147ddc, Pointer,
                            data_1048d718, data_1048d71c, data_10147dcc, Pointer, data_10485ed8,
                            data_10486e88, data_10147dbc, Pointer, data_10485ed0, data_10486d38,
                            data_10147dac);

extern "C" bool fn_0285c454(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
