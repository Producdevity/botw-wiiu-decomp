#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0291f0f4(void*, const void*);

extern "C" unsigned char data_101646a0[];

extern "C" void* fn_029180f4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(48);
        if (!storage)
            return storage;
    }
    fn_0291f0f4(storage, arg);
    *(const void**)((char*)storage + 12) = data_101646a0;
    return storage;
}

extern "C" void fn_0291f184(void* object, unsigned flags);

extern "C" void fn_02918158(void* object, unsigned flags) {
    teardown::destroy<fn_0291f184, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_0291f3f4(void*);

extern "C" int fn_0294bf4c(int);

extern "C" void fn_030ea2e0(void*);

extern "C" bool fn_0378da88(void*);

extern "C" void fn_029181b4(s32* object) {
    if (fn_0378da88((void*)(fn_0294bf4c(*object))) == 0) {
        fn_030ea2e0(object);
    }
    fn_0291f3f4(object);
}

extern "C" bool fn_0291863c(void*) { return false; }

extern "C" bool fn_02918644(void*) { return false; }

extern "C" bool fn_0291864c(void* p) { return true; }

extern "C" bool fn_02918654(void* p) { return false; }

extern "C" bool fn_0291865c(void* p) { return false; }

extern "C" bool fn_02918664(void*) { return true; }

extern "C" void fn_0291866c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0291867c(const void* object) {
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

extern "C" void* fn_02918684(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_029186a4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_029186ac(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048de24, data_1048de28, data_1016466c, Pointer,
                            data_1048de1c, data_1048de20, data_1016465c, Pointer, data_10485ed8,
                            data_10486e88, data_1016464c, Pointer, data_10485ed0, data_10486d38,
                            data_1016463c);

extern "C" bool fn_02918780(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
