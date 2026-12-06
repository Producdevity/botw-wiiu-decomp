#include "botw/ghs_intrinsics.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

struct DualInterfaceObject;

extern "C" void fn_039883bc(DualInterfaceObject* object, unsigned flags);

extern "C" void fn_028616c4(void* object, unsigned flags) {
    if (object) {
        unsigned char* bytes = static_cast<unsigned char*>(object);
        fn_039883bc(reinterpret_cast<DualInterfaceObject*>(bytes + 0x1c), 2);
        fn_0378da14(object);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void* fn_02861728(void* p) { return (char*)p + 16; }

extern "C" void* fn_02861734(void* p) { return (char*)p + 16; }

extern "C" void fn_0308e6d0(void*);

namespace {
inline void destroy(void* object, int flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378da14((char*)object + 0x10);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_0286173c(void* object, unsigned flags) { destroy(object, flags); }

extern "C" void fn_02862dd4(void* object, unsigned flags);

extern "C" void fn_02861838(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02862dd4, 0, 0>(object, release_flags);
}

typedef int s32;

extern "C" void fn_02861d20(void*, int);

extern "C" void fn_02c1a484(void*);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" s32 data_101489bc;

extern "C" void fn_02861db0(void** object) {
    fn_02861d20(object, 1);
    fn_02c1a484(*object);
    fn_037b8284(object, &data_101489bc, 0);
}

extern "C" void fn_02c1a5fc(void*);

extern "C" s32 data_101489d8;

extern "C" void fn_02861dfc(void** object) {
    fn_02861d20(object, 0);
    fn_02c1a5fc(*object);
    fn_037b8284(object, &data_101489d8, 0);
}

extern "C" void fn_02863284(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10148a14;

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

extern "C" void fn_0286212c(void* object) {
    Registration registration;

    fn_02863284(object);
    registration.second = &data_10263910;
    registration.first = &data_10148a14;
    fn_030e9aa8(object, ((Object*)object)->member, &registration.first);
}

extern "C" bool fn_02862658(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02862664(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02862670(void* p) { return false; }

extern "C" bool fn_02862678(void* p) { return false; }

extern "C" bool fn_02862680(void* p) { return true; }

extern "C" bool fn_02862688(void* p) { return false; }

extern "C" bool fn_02862690(void* p) { return false; }

extern "C" bool fn_02862698(void* p) { return true; }

extern "C" unsigned fn_028626a4(void* p) { return *(unsigned*)((char*)p + 24); }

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

extern "C" void* fn_028626ac(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028626cc(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d758, data_1048d75c, data_10148958, Pointer,
                            data_1048d718, data_1048d71c, data_10148948, Pointer, data_10485ed8,
                            data_10486e88, data_10148938, Pointer, data_10485ed0, data_10486d38,
                            data_10148928);

extern "C" bool fn_028626e0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
