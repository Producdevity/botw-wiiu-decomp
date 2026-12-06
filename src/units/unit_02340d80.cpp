#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02340abc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02340b10(void* p) { return true; }

extern "C" void fn_030ea2cc(void*);

extern "C" int fn_03794838(void*, void*, void*);

namespace {
struct PointerPairTarget {
    char unknown_0[0x14];
    void** first;
    void** second;
};
} // namespace

extern "C" void fn_02340c3c(void* object) {
    if (fn_03794838(object, *static_cast<PointerPairTarget*>(object)->first,
                    *static_cast<PointerPairTarget*>(object)->second) != 0) {
        fn_030ea2cc(object);
    }
}

extern "C" unsigned data_104b9b24;

extern "C" float data_104b9b28;

extern "C" float data_104b9b2c;

extern "C" unsigned data_104b9b30;

extern "C" const float data_10089834;

extern "C" const float data_10089838;

extern "C" void fn_02340d80() {
    data_104b9b24 = 0;
    data_104b9b28 = data_10089834;
    data_104b9b2c = data_10089838;
    data_104b9b30 = 0x8004efu;
}

extern "C" bool fn_02340dc0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02340dcc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02340dd8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02340de4(void* p) { return false; }

extern "C" bool fn_02340dec(void* p) { return false; }

extern "C" bool fn_02340df4(void* p) { return true; }

extern "C" bool fn_02340dfc(void* p) { return false; }

extern "C" bool fn_02340e04(void* p) { return false; }

extern "C" bool fn_02340e0c(void* p) { return true; }

extern "C" void* fn_02340e18(void*, void*) { return 0; }

extern "C" int fn_02340e20(const void*) { return 0; }

extern "C" bool fn_02340e28(void* p) { return true; }

extern "C" void* fn_02340e30(const void*) { return 0; }

extern "C" bool fn_02340e38(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02340e4c(void*) {}

extern "C" void* fn_02340e50(const void*, unsigned int) { return 0; }

extern "C" bool fn_02340e58(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489f3c, data_10489f40, data_100897d4, Pointer,
                            data_10487130, data_10487158, data_100897c4, Pointer, data_10485ed4,
                            data_10486d3c, data_100897b4, Pointer, data_10485ed0, data_10486d38,
                            data_100897a4);

extern "C" bool fn_02340e60(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
