#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02921ba0(void*, const void*);

extern "C" unsigned char data_1016ad10[];

extern "C" void* fn_02937514(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(48);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02921ba0(storage, a);
    *(const void**)((char*)storage + 12) = data_1016ad10;
    *(unsigned*)((char*)storage + 44) = 0;
    return storage;
}

extern "C" void fn_02921c04(void* object, unsigned flags);

extern "C" void fn_02937580(void* object, unsigned flags) {
    teardown::destroy<fn_02921c04, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_02921c68(void*);

extern "C" void fn_030ea03c(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1016acf4;

namespace {
struct Object {
    unsigned char unknown_0[0x2C];
    unsigned char member[1];
};

struct Registration {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_029375e4(void* object) {
    Registration registration;

    fn_02921c68(object);
    registration.second = &data_10263910;
    registration.first = &data_1016acf4;
    fn_030ea03c(object, ((Object*)object)->member, &registration.first);
}

extern "C" bool fn_029377d8(void*) { return false; }

extern "C" bool fn_029377e0(void*) { return false; }

extern "C" bool fn_029377e8(void* p) { return true; }

extern "C" bool fn_029377f0(void* p) { return false; }

extern "C" bool fn_029377f8(void* p) { return false; }

extern "C" bool fn_02937800(void*) { return true; }

extern "C" void fn_02937808(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02937818(const void* object) {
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

extern "C" void* fn_02937820(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02937840(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02937848(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048e070, data_1048e074, data_1016ace4, Pointer,
                            data_1048dea8, data_1048dea4, data_1016acd4, Pointer, data_1048cba8,
                            data_1048cbac, data_1016acc4, Token, data_10485ed8, data_10486e88,
                            data_1016acb4, Token, data_10485ed0, data_10486d38, data_1016aca4);

extern "C" bool fn_02937924(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
