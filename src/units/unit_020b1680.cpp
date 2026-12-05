#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020b0e54(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_020b129c(void* p) { return true; }

extern "C" bool fn_020b16d4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020b16e0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020b16ec(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020b16f8(void* p) { return false; }

extern "C" bool fn_020b1700(void* p) { return false; }

extern "C" bool fn_020b1710(void* p) { return false; }

extern "C" bool fn_020b1718(void* p) { return false; }

extern "C" bool fn_020b1720(void* p) { return true; }

extern "C" void* fn_020b172c(void*, void*) { return 0; }

extern "C" int fn_020b1734(const void*) { return 0; }

extern "C" bool fn_020b173c(void* p) { return true; }

extern "C" void* fn_020b1744(const void*) { return 0; }

extern "C" bool fn_020b174c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020b1760(void*) {}

extern "C" void* fn_020b1764(const void*, unsigned int) { return 0; }

extern "C" bool fn_020b1920(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487264, data_10487268, data_100149d8, Token,
                            data_10485ed4, data_10486d3c, data_100149c8, Token, data_10485ed0,
                            data_10486d38, data_100149b8);

extern "C" bool fn_020b1928(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
