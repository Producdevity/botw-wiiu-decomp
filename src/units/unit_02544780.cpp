#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_027808c0(void* object, unsigned flags);

extern "C" void fn_02543adc(void* object, unsigned flags) {
    teardown::destroy<fn_027808c0, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_02780ac4(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_100dae98;

namespace {
struct Object {
    char padding_26C[0x26C];
    char member;
};
} // namespace

extern "C" void fn_0254472c(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_02780ac4(object);
    registration.second = &data_10263910;
    registration.first = &data_100dae98;
    fn_030e9b44(object, &((Object*)object)->member, &registration.first);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025447d4(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

extern "C" bool fn_0254490c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02544918(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02544924(void* p) { return false; }

extern "C" bool fn_0254492c(void* p) { return false; }

extern "C" bool fn_02544934(void* p) { return true; }

extern "C" bool fn_0254493c(void* p) { return false; }

extern "C" bool fn_02544944(void* p) { return false; }

extern "C" bool fn_0254494c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02544964(const void* object) {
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

extern "C" void* fn_0254496c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0254498c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02544994(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" unsigned fn_025449a0(void* p) { return *(unsigned*)((char*)p + 600); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b834, data_1048b830, data_100dae28, Pointer,
                            data_1048b82c, data_1048b828, data_100dae18, Pointer, data_10485ed8,
                            data_10486e88, data_100dae08, Pointer, data_10485ed0, data_10486d38,
                            data_100dadf8);

extern "C" bool fn_025449a8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
