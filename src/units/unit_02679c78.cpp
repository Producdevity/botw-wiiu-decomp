#include "botw/teardown.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_026749c0(void*, const void*);

extern "C" unsigned char data_10106ed4[];

extern "C" void* fn_02679450(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_026749c0(storage, a);
    *(const void**)((char*)storage + 12) = data_10106ed4;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_02674a24(void* object, unsigned flags);

extern "C" void fn_026794bc(void* object, unsigned flags) {
    teardown::destroy<fn_02674a24, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_02674a8c(void*);

extern "C" void fn_030ea03c(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10106ebc;

namespace {
struct Fn02679c24Self {
    char unknown_0[0x20];
    char member_20[1];
};

struct Fn02679c24Self2 {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_02679c24(void* object) {
    Fn02679c24Self2 pair;

    fn_02674a8c(object);
    pair.second = &data_10263910;
    pair.first = &data_10106ebc;
    fn_030ea03c(object, static_cast<Fn02679c24Self*>(object)->member_20, &pair.first);
}

extern "C" bool fn_02679ea0(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0267a014(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0267a020(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0267a02c(void*) { return false; }

extern "C" bool fn_0267a034(void*) { return false; }

extern "C" bool fn_0267a03c(void* p) { return true; }

extern "C" bool fn_0267a044(void* p) { return false; }

extern "C" bool fn_0267a04c(void* p) { return false; }

extern "C" bool fn_0267a054(void*) { return true; }

extern "C" void fn_0267a05c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0267a1b8(const void* object) {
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

extern "C" void* fn_0267a1c0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0267a1e0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0267a1e8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c37c, data_1048c378, data_10106e50, Pointer,
                            data_1048c33c, data_1048c340, data_10106e40, Pointer, data_10485ed8,
                            data_10486e88, data_10106e30, Pointer, data_10485ed0, data_10486d38,
                            data_10106e20);

extern "C" bool fn_0267a1f4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
