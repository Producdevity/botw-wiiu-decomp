#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02340208(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0234025c(void* p) { return true; }

extern "C" void fn_030ea2cc(void*);

extern "C" int fn_03794838(void*, void*, void*);

namespace {
struct PointerPairTarget {
    char unknown_0[0x14];
    void** first;
    void** second;
};
} // namespace

extern "C" void fn_023403b0(void* object) {
    if (fn_03794838(object, *static_cast<PointerPairTarget*>(object)->first,
                    *static_cast<PointerPairTarget*>(object)->second) != 0) {
        fn_030ea2cc(object);
    }
}

extern "C" unsigned data_104b9b04;

extern "C" float data_104b9b08;

extern "C" float data_104b9b0c;

extern "C" unsigned data_104b9b10;

extern "C" const float data_10089544;

extern "C" const float data_10089548;

extern "C" void fn_023404f4() {
    data_104b9b04 = 0;
    data_104b9b08 = data_10089544;
    data_104b9b0c = data_10089548;
    data_104b9b10 = 0x8004efu;
}

extern "C" bool fn_02340534(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02340540(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0234054c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02340558(void* p) { return false; }

extern "C" bool fn_02340560(void* p) { return false; }

extern "C" bool fn_02340568(void* p) { return true; }

extern "C" bool fn_02340570(void* p) { return false; }

extern "C" bool fn_02340578(void* p) { return false; }

extern "C" bool fn_02340580(void* p) { return true; }

extern "C" void* fn_0234058c(void*, void*) { return 0; }

extern "C" int fn_02340594(const void*) { return 0; }

extern "C" bool fn_0234059c(void* p) { return true; }

extern "C" void* fn_023405a4(const void*) { return 0; }

extern "C" bool fn_023405ac(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023405c0(void*) {}

extern "C" void* fn_023405c4(const void*, unsigned int) { return 0; }

extern "C" bool fn_023405cc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489f2c, data_10489f30, data_100894e4, Pointer,
                            data_10487130, data_10487158, data_100894d4, Pointer, data_10485ed4,
                            data_10486d3c, data_100894c4, Pointer, data_10485ed0, data_10486d38,
                            data_100894b4);

extern "C" bool fn_023405d4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
