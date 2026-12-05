#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025a0360(void*, const void*);

extern "C" unsigned char data_10128850[];

extern "C" void* fn_0276869c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(64);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_025a0360(storage, a);
    *(const void**)((char*)storage + 12) = data_10128850;
    *(unsigned*)((char*)storage + 60) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02768708(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0276875c(void*, void*) { return true; }

typedef int s32;

struct EnemyDefaultReaction;

extern "C" void fn_025a1c34(EnemyDefaultReaction*);

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10128830;

extern "C" void fn_02768770(void* object) {
    struct {
        const void* string;
        const void* vtable;
    } name;

    fn_025a1c34((EnemyDefaultReaction*)object);
    name.vtable = &data_10263910;
    name.string = &data_10128830;
    fn_030ea284(object, (char*)object + 0x3C, &name.string);
}

extern "C" unsigned data_104e3524;

extern "C" float data_104e3528;

extern "C" float data_104e352c;

extern "C" unsigned data_104e3530;

extern "C" const float data_10128848;

extern "C" const float data_1012884c;

extern "C" void fn_02768974() {
    data_104e3524 = 0;
    data_104e3528 = data_10128848;
    data_104e352c = data_1012884c;
    data_104e3530 = 0x8004efu;
}

extern "C" bool fn_027689b4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027689c0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027689cc(void*) { return false; }

extern "C" bool fn_027689d4(void*) { return false; }

extern "C" bool fn_027689dc(void* p) { return true; }

extern "C" bool fn_027689e4(void* p) { return false; }

extern "C" bool fn_027689ec(void* p) { return false; }

extern "C" bool fn_027689f4(void*) { return true; }

extern "C" void fn_027689fc(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02768a0c(const void* object) {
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

extern "C" void* fn_02768a14(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02768a34(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02768a3c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02768a48(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048cc8c, data_1048cc90, data_10128810, Pointer,
                            data_1048b1d4, data_1048b1d8, data_10128800, Pointer, data_10485ed8,
                            data_10486e88, data_101287f0, Pointer, data_10485ed0, data_10486d38,
                            data_101287e0);

extern "C" bool fn_02768a50(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
