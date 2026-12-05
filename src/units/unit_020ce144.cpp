#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_020cd3d0(void* object, unsigned flags);

extern "C" void fn_020cdf28(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_020cd3d0, 0, 0>(object, release_flags);
}

extern "C" unsigned data_1049dac0;

extern "C" float data_1049dac4;

extern "C" float data_1049dac8;

extern "C" unsigned data_1049dacc;

extern "C" const float data_10018f68;

extern "C" const float data_10018f6c;

extern "C" void fn_020ce144() {
    data_1049dac0 = 0;
    data_1049dac4 = data_10018f68;
    data_1049dac8 = data_10018f6c;
    data_1049dacc = 0x8004efu;
}

extern "C" bool fn_020ce184(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020ce190(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020ce19c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020ce1a8(void* p) { return false; }

extern "C" bool fn_020ce1b0(void* p) { return false; }

extern "C" bool fn_020ce1b8(void* p) { return true; }

extern "C" bool fn_020ce1c0(void* p) { return false; }

extern "C" bool fn_020ce1c8(void* p) { return false; }

extern "C" bool fn_020ce1d0(void* p) { return true; }

extern "C" void* fn_020ce1dc(void*, void*) { return 0; }

extern "C" int fn_020ce1e4(const void*) { return 0; }

extern "C" bool fn_020ce1ec(void* p) { return true; }

extern "C" void* fn_020ce1f4(const void*) { return 0; }

extern "C" bool fn_020ce1fc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020ce210(void*) {}

extern "C" void* fn_020ce214(const void*, unsigned int) { return 0; }

extern "C" bool fn_020ce21c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048751c, data_10487518, data_10018f44, Pointer,
                            data_10487514, data_10487510, data_10018f34, Pointer, data_10485ed4,
                            data_10486d3c, data_10018f24, Pointer, data_10485ed0, data_10486d38,
                            data_10018f14);

extern "C" bool fn_020ce224(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
