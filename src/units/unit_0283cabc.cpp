#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025a0360(void*, const void*);

extern "C" unsigned char data_10142e1c[];

extern "C" void* fn_0283c704(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(68);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_025a0360(storage, a);
    *(const void**)((char*)storage + 12) = data_10142e1c;
    *(unsigned*)((char*)storage + 60) = 0;
    *(unsigned char*)((char*)storage + 64) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0283c774(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0283c7c8(void*, void*) { return true; }

extern "C" void fn_025a1ce8(void* object, void* context);

extern "C" void fn_0283c854(void* object);

extern "C" void fn_0283c9d4(void* object, void* context) {
    __schedule_barrier();
    fn_025a1ce8(object, context);
    fn_0283c854(object);
}

typedef int s32;

struct EnemyDefaultReaction;

extern "C" void fn_025a1c34(EnemyDefaultReaction*);

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10142df0;

extern "C" void fn_0283ca10(void* object) {
    struct {
        const void* string;
        const void* vtable;
    } name;

    fn_025a1c34((EnemyDefaultReaction*)object);
    name.vtable = &data_10263910;
    name.string = &data_10142df0;
    fn_030ea284(object, (char*)object + 0x3C, &name.string);
}

extern "C" int fn_025a0e1c(void*);

extern "C" void fn_0283c854(void*);

extern "C" s32 fn_0283ca64(void* object) {
    if (fn_025a0e1c(object) != 0) {
        fn_0283c854(object);
        return 1;
    }
    return 0;
}

extern "C" bool fn_0283cce4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0283ccf0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0283ccfc(void*) { return false; }

extern "C" bool fn_0283cd04(void*) { return false; }

extern "C" bool fn_0283cd0c(void* p) { return true; }

extern "C" bool fn_0283cd14(void* p) { return false; }

extern "C" bool fn_0283cd1c(void* p) { return false; }

extern "C" bool fn_0283cd24(void*) { return true; }

extern "C" void fn_0283cd2c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0283cd3c(const void* object) {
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

extern "C" void* fn_0283cd44(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0283cd64(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0283cd6c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0283cd78(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d528, data_1048d52c, data_10142db0, Pointer,
                            data_1048b1d4, data_1048b1d8, data_10142da0, Pointer, data_10485ed8,
                            data_10486e88, data_10142d90, Pointer, data_10485ed0, data_10486d38,
                            data_10142d80);

extern "C" bool fn_0283cd80(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
