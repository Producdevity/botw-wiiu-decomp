#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_scalar.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_027ded5c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_027dedb0(void* p) { return true; }

extern "C" void* data_1047be88;

extern "C" int fn_0366b708(int);

namespace {
struct Slot {
    char unknown_0[12];
    int id;
};

struct Manager {
    char unknown_0[1116];
    unsigned int count;
    char unknown_460[4];
    Slot* slots;
};
} // namespace

extern "C" int fn_027dedb8() {
    Manager* manager = (Manager*)data_1047be88;
    int id;

    if (manager != 0) {
        id = 0;
        if (manager->count > 3U) {
            id = manager->slots->id;
        }
        if (fn_0366b708(id) != 0) {
            return 1;
        }
        return 0;
    }
    return 0;
}

typedef int s32;

typedef float f32;

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" f32 data_10134e98;

extern "C" s32 data_10134f1c;

namespace {
struct VirtualMethodTarget {
    char unknown_0[0xE8];
    void* const* vtable;
};
} // namespace

extern "C" void fn_027df698(void** object) {
    VirtualMethodTarget* owner = static_cast<VirtualMethodTarget*>(*object);
    reinterpret_cast<s32 (*)(VirtualMethodTarget*, s32, f32)>(owner->vtable[187])(owner, 0,
                                                                                  data_10134e98);
    fn_037b8284(object, &data_10134f1c, 0);
}

extern "C" bool fn_027e0540(void* owner, const float* input, const void* key) {
    return lookup_copy::store_scalar<2>(owner, input, key);
}

extern "C" bool fn_027e06a0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027e06ac(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027e06b8(void* p) { return false; }

extern "C" bool fn_027e06c0(void* p) { return false; }

extern "C" bool fn_027e06c8(void* p) { return true; }

extern "C" bool fn_027e06d0(void* p) { return false; }

extern "C" bool fn_027e06d8(void* p) { return false; }

extern "C" bool fn_027e06e0(void* p) { return true; }

extern "C" int fn_027e0844(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_027e084c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_027e086c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027e0874(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048cf54, data_1048cf58, data_10134e78, Token,
                            data_10485ed8, data_10486e88, data_10134e58, Token, data_10485ed0,
                            data_10486d38, data_10134e48);

extern "C" bool fn_027e0880(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
