#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" int fn_028bf6a0(void* p) { return 12; }

extern "C" int data_1015777c;

extern "C" void* fn_025a0360(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_028bf6a8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(108);
        if (!storage)
            return storage;
    }
    fn_025a0360(storage, arg);
    *(const void**)((char*)storage + 12) = &data_1015777c;
    *(unsigned*)((char*)storage + 60) = 0;
    *(unsigned char*)((char*)storage + 64) = 0;
    *(unsigned char*)((char*)storage + 65) = 0;
    *(unsigned char*)((char*)storage + 66) = 0;
    *(unsigned char*)((char*)storage + 67) = 0;
    *(unsigned*)((char*)storage + 68) = 0;
    if (!((char*)storage + 72))
        fn_0308e578(36);
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_028bf738(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_028bf78c(void* p) { return true; }

typedef int s32;

struct EnemyDefaultReaction;

extern "C" void fn_025a1c34(EnemyDefaultReaction*);

extern "C" bool fn_030e9d18(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_101576d8;

extern "C" void fn_028c0f50(void* object) {
    struct {
        const void* string;
        const void* vtable;
    } name;

    fn_025a1c34((EnemyDefaultReaction*)object);
    name.vtable = &data_10263910;
    name.string = &data_101576d8;
    fn_030e9d18(object, (char*)object + 0x3C, &name.string);
}

extern "C" bool fn_028c1900(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028c190c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028c1918(void* p) { return false; }

extern "C" bool fn_028c1920(void* p) { return false; }

extern "C" bool fn_028c1928(void* p) { return true; }

extern "C" bool fn_028c1930(void* p) { return false; }

extern "C" bool fn_028c1938(void* p) { return false; }

extern "C" bool fn_028c1940(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_028c1958(const void* object) {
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

extern "C" void* fn_028c1960(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028c1980(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028c1988(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048db3c, data_1048db38, data_101574e4, Pointer,
                            data_1048b1d4, data_1048b1d8, data_101574d4, Pointer, data_10485ed8,
                            data_10486e88, data_101574c4, Pointer, data_10485ed0, data_10486d38,
                            data_101574b4);

extern "C" bool fn_028c1994(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
