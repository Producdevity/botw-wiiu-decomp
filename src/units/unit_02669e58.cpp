#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025121a4(void*, const void*);

extern "C" unsigned char data_101047b8[];

extern "C" void* fn_026699d0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(192);
        if (!storage)
            return storage;
    }
    fn_025121a4(storage, arg);
    *(const void**)((char*)storage + 12) = data_101047b8;
    return storage;
}

extern "C" void fn_0251238c(void* object, unsigned flags);

extern "C" void fn_02669a34(void* object, unsigned flags) {
    teardown::destroy<fn_0251238c, 0, 0>(object, flags);
}

extern "C" void fn_025124b4(void* object);

extern "C" void fn_02669a8c(void* object);

extern "C" void fn_02669a9c(void* object) {
    __schedule_barrier();
    fn_025124b4(object);
    fn_02669a8c(object);
}

namespace {
struct Object {
    char padding_0[0x98];
    signed char value_98;
    signed char value_99;
};
} // namespace

extern "C" void fn_02512d14(void*);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" int data_10104768;

extern "C" void fn_02669b4c(void* object) {
    fn_02512d14(object);
    ((Object*)object)->value_99 = 0;
    ((Object*)object)->value_98 = 0;
    fn_037b8284(object, &data_10104768, 0);
}

extern "C" bool fn_02669eac(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02669eb8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02669ec4(void*) { return false; }

extern "C" bool fn_02669ecc(void*) { return false; }

extern "C" bool fn_02669ed4(void* p) { return true; }

extern "C" bool fn_02669edc(void* p) { return false; }

extern "C" bool fn_02669ee4(void* p) { return false; }

extern "C" bool fn_02669eec(void*) { return true; }

extern "C" void fn_02669ef4(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02669f04(const void* object) {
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

extern "C" void* fn_02669f0c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02669f2c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02669f34(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c2f4, data_1048c2f8, data_10104738, Pointer,
                            data_1048b61c, data_1048b618, data_10104728, Pointer, data_10485ed8,
                            data_10486e88, data_10104718, Pointer, data_10485ed0, data_10486d38,
                            data_10104708);

extern "C" bool fn_02669f48(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
