#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/ranged_handle.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_025361cc(void* p) { return true; }

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025361d4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" void fn_02a07650(void* object, int value);

extern "C" void fn_0308e6d0(void*);

struct Opaque_02536384 {
    unsigned char unknown_0[32];
    RangedHandle handle_20;
    unsigned char unknown_3c[24];
    unsigned char base_54[4];
};

extern "C" void fn_02536384(Opaque_02536384* self, unsigned flags) {
    if (self) {
        fn_02a07650(self->base_54, 2);
        self->handle_20.release();
        fn_037b7d90(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" bool fn_02537988(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02537994(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025379a0(void* p) { return false; }

extern "C" bool fn_025379a8(void* p) { return true; }

extern "C" bool fn_025379b0(void* p) { return false; }

extern "C" int fn_025379c8(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_025379d0(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_025379f0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025379f8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b734, data_1048b738, data_100d8510, Token,
                            data_10485ed8, data_10486e88, data_100d8500, Token, data_10485ed0,
                            data_10486d38, data_100d84f0);

extern "C" bool fn_02537a08(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
