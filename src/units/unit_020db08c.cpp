#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020dabb4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_020dac08(void* p) { return true; }

extern "C" unsigned fn_0348609c(int);

extern "C" void fn_03489294(void*, int);

extern "C" int fn_0379a17c(void*);

namespace {
struct Owner {
    char unknown_0[0xF4];
    int target;
};
struct OwnerActiveFlag {
    Owner* owner;
    char unknown_4[0x28];
    unsigned char active;
};
} // namespace

extern "C" void fn_020dad40(void* self) {
    Owner* owner = static_cast<OwnerActiveFlag*>(self)->owner;
    int target = owner->target;
    if (target != 0 && fn_0348609c(target) != 1) {
        if (fn_0379a17c(owner) != 0) {
            static_cast<OwnerActiveFlag*>(self)->active = 1;
            return;
        }
        if (static_cast<OwnerActiveFlag*>(self)->active != 0)
            fn_03489294((void*)target, 1);
    }
}

extern "C" unsigned data_1049e3cc;

extern "C" float data_1049e3d0;

extern "C" float data_1049e3d4;

extern "C" unsigned data_1049e3d8;

extern "C" const float data_1001b244;

extern "C" const float data_1001b248;

extern "C" void fn_020db08c() {
    data_1049e3cc = 0;
    data_1049e3d0 = data_1001b244;
    data_1049e3d4 = data_1001b248;
    data_1049e3d8 = 0x8004efu;
}

extern "C" bool fn_020db0cc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_020db110(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020db11c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020db128(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020db134(void* p) { return false; }

extern "C" bool fn_020db13c(void* p) { return false; }

extern "C" bool fn_020db144(void* p) { return true; }

extern "C" bool fn_020db14c(void* p) { return false; }

extern "C" bool fn_020db154(void* p) { return false; }

extern "C" bool fn_020db15c(void* p) { return true; }

extern "C" void* fn_020db168(void*, void*) { return 0; }

extern "C" int fn_020db170(const void*) { return 0; }

extern "C" bool fn_020db178(void* p) { return true; }

extern "C" void* fn_020db180(const void*) { return 0; }

extern "C" bool fn_020db188(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020db19c(void*) {}

extern "C" void* fn_020db1a0(const void*, unsigned int) { return 0; }

extern "C" bool fn_020db338(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104875fc, data_10487600, data_1001b1f4, Token,
                            data_10485ed4, data_10486d3c, data_1001b1e4, Token, data_10485ed0,
                            data_10486d38, data_1001b1d4);

extern "C" bool fn_020db340(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
