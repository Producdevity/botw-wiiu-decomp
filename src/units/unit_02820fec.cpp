#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02820b8c(void* p) { return false; }

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02820c80(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02820e18(void* p) { return true; }

typedef int s32;

struct EnemyDefaultReaction;

extern "C" void fn_025a1c34(EnemyDefaultReaction*);

extern "C" void fn_030ea23c(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1013ec98;

extern "C" void fn_02820f98(void* object) {
    struct {
        const void* string;
        const void* vtable;
    } name;

    fn_025a1c34((EnemyDefaultReaction*)object);
    name.vtable = &data_10263910;
    name.string = &data_1013ec98;
    fn_030ea23c(object, (char*)object + 0x3C, &name.string);
}

extern "C" bool fn_0282102c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02821038(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02821044(void* p) { return false; }

extern "C" bool fn_0282104c(void* p) { return false; }

extern "C" bool fn_02821054(void* p) { return true; }

extern "C" bool fn_0282105c(void* p) { return false; }

extern "C" bool fn_02821064(void* p) { return false; }

extern "C" bool fn_0282106c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02821084(const void* object) {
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
    unsigned char unknown_0[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_0282108c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028210ac(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028210b4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_028210c0(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d378, data_1048d37c, data_1013ec40, Pointer,
                            data_1048b1d4, data_1048b1d8, data_1013ec30, Pointer, data_10485ed8,
                            data_10486e88, data_1013ec20, Pointer, data_10485ed0, data_10486d38,
                            data_1013ec10);

extern "C" bool fn_028210c8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
