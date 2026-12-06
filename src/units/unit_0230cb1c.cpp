#include "botw/ghs_intrinsics.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030bb614(void*, unsigned);

extern "C" void fn_030eb73c(void*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_030bb614((char*)object + 0x28, 2U);
        fn_030eb73c((char*)object + 4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_0230c078(void* object, unsigned flags) { destroy(object, flags); }

extern "C" void fn_03467dd8(void);

namespace {
struct Vtable {
    unsigned char unknown_0[0x16C];
    int (*check)(void*);
};

struct Target {
    unsigned char unknown_0[0xE8];
    Vtable* vtable;
};

struct TargetCheckOwner {
    Target* target;
    unsigned char unknown_4[0x20];
    signed char flag_24;
};
} // namespace

extern "C" void fn_0230c72c(void* object) {
    Target* target = static_cast<TargetCheckOwner*>(object)->target;
    static_cast<TargetCheckOwner*>(object)->flag_24 = 0;
    if (target->vtable->check(target) != 0) {
        fn_03467dd8();
    }
}

extern "C" bool fn_0230cb14(void* p) { return false; }

extern "C" bool fn_0230cb70(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_0230cbb4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0230cbc0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0230cbcc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0230cbd8(void* p) { return false; }

extern "C" bool fn_0230cbe0(void* p) { return false; }

extern "C" bool fn_0230cbe8(void* p) { return true; }

extern "C" bool fn_0230cbf0(void* p) { return false; }

extern "C" bool fn_0230cbf8(void* p) { return true; }

extern "C" void* fn_0230cc04(void*, void*) { return 0; }

extern "C" int fn_0230cc0c(const void*) { return 0; }

extern "C" bool fn_0230cc14(void* p) { return true; }

extern "C" void* fn_0230cc1c(const void*) { return 0; }

extern "C" bool fn_0230cc24(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0230cc38(void*) {}

extern "C" void* fn_0230cc3c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0230cf84(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489c70, data_10489c74, data_10081908, Token,
                            data_10485ed4, data_10486d3c, data_100818c8, Token, data_10485ed0,
                            data_10486d38, data_100818b8);

extern "C" bool fn_0230cf8c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
