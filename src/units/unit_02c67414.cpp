#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c66720(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02c66774(void* p) { return true; }

extern "C" void fn_02c6677c(void*) {}

extern "C" void fn_02c6681c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02c66870(void* p) { return true; }

extern "C" void* fn_0330c2b0(int);

extern "C" void fn_0378a24c(void*, void*);

extern "C" int fn_0378dce8(int, void*, void*);

namespace {
struct VirtualObject {
    char unknown_0[0xE8];
    void* const* vtable;
};
struct Provider {
    char unknown_0[0xFC];
    void* const* vtable;
};
} // namespace

extern "C" void fn_02c671f0(int* handle) {
    void* instance = fn_0330c2b0(*handle);
    if (instance != 0) {
        Provider* provider =
            ((Provider * (*)(void*))((VirtualObject*)instance)->vtable[263])(instance);
        if (provider != 0) {
            int target = ((int (*)(void*))provider->vtable[81])(provider);
            if (target != 0) {
                fn_0378dce8(target + 1352, 0, 0);
                fn_0378a24c((void*)target, 0);
            }
        }
    }
}

extern "C" bool fn_02c674a4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02c674e8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c674f4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c67500(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02c6750c(void* p) { return false; }

extern "C" bool fn_02c67514(void* p) { return false; }

extern "C" bool fn_02c6751c(void* p) { return true; }

extern "C" bool fn_02c67524(void* p) { return false; }

extern "C" bool fn_02c6752c(void* p) { return false; }

extern "C" bool fn_02c67534(void* p) { return true; }

extern "C" void* fn_02c67540(void*, void*) { return 0; }

extern "C" int fn_02c67548(const void*) { return 0; }

extern "C" bool fn_02c67550(void* p) { return true; }

extern "C" void* fn_02c67558(const void*) { return 0; }

extern "C" bool fn_02c67560(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c67574(void*) {}

extern "C" void* fn_02c67578(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c67710(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fe70, data_10490ee4, data_101c9398, Token,
                            data_10485ed4, data_10486d3c, data_101c9388, Token, data_10485ed0,
                            data_10486d38, data_101c9378);

extern "C" bool fn_02c67718(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
