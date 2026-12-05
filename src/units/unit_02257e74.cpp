#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0225788c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void fn_022579d0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02257a24(void* p) { return true; }

extern "C" unsigned data_104b0478;

extern "C" float data_104b047c;

extern "C" float data_104b0480;

extern "C" unsigned data_104b0484;

extern "C" const float data_10063460;

extern "C" const float data_10063464;

extern "C" void fn_02257e74() {
    data_104b0478 = 0;
    data_104b047c = data_10063460;
    data_104b0480 = data_10063464;
    data_104b0484 = 0x8004efu;
}

extern "C" bool fn_02257eb4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02257ec0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02257ecc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02257ed8(void* p) { return false; }

extern "C" bool fn_02257ee0(void* p) { return false; }

extern "C" bool fn_02257ee8(void* p) { return true; }

extern "C" bool fn_02257ef0(void* p) { return false; }

extern "C" bool fn_02257ef8(void* p) { return false; }

extern "C" bool fn_02257f00(void* p) { return true; }

extern "C" void* fn_02257f0c(void*, void*) { return 0; }

extern "C" int fn_02257f14(const void*) { return 0; }

extern "C" bool fn_02257f1c(void* p) { return true; }

extern "C" void* fn_02257f24(const void*) { return 0; }

extern "C" bool fn_02257f2c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02257f40(void*) {}

extern "C" void* fn_02257f44(const void*, unsigned int) { return 0; }

extern "C" bool fn_02257f4c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104890b8, data_104890bc, data_10063428, Pointer,
                            data_10487388, data_10487384, data_10063418, Pointer, data_10487130,
                            data_10487158, data_10063408, Token, data_10485ed4, data_10486d3c,
                            data_100633f8, Token, data_10485ed0, data_10486d38, data_100633e8);

extern "C" bool fn_02257f54(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
