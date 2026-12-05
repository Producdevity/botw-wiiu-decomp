#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0221fe70(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0221fec4(void* p) { return true; }

extern "C" void fn_0221fecc(void* p) { *((unsigned char*)p + 11) |= 4; }

extern "C" bool fn_02220148(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02220154(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02220160(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0222016c(void* p) { return false; }

extern "C" bool fn_02220174(void* p) { return false; }

extern "C" bool fn_0222017c(void* p) { return true; }

extern "C" bool fn_02220184(void* p) { return false; }

extern "C" bool fn_0222018c(void* p) { return false; }

extern "C" bool fn_02220194(void* p) { return true; }

extern "C" void* fn_022201a0(void*, void*) { return 0; }

extern "C" int fn_022201a8(const void*) { return 0; }

extern "C" bool fn_022201b0(void* p) { return true; }

extern "C" void* fn_022201b8(const void*) { return 0; }

extern "C" bool fn_022201c0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022201d4(void*) {}

extern "C" void* fn_022201d8(const void*, unsigned int) { return 0; }

extern "C" bool fn_022201e0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488dcc, data_10488dd0, data_10059788, Token,
                            data_10485ed4, data_10486d3c, data_10059778, Token, data_10485ed0,
                            data_10486d38, data_10059768);

extern "C" bool fn_022201e8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
