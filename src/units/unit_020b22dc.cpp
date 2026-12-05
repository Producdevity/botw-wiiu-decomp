#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020b1ae0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_020b1ef8(void* p) { return true; }

extern "C" bool fn_020b2330(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020b233c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020b2348(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020b2354(void* p) { return false; }

extern "C" bool fn_020b235c(void* p) { return false; }

extern "C" bool fn_020b236c(void* p) { return false; }

extern "C" bool fn_020b2374(void* p) { return false; }

extern "C" bool fn_020b237c(void* p) { return true; }

extern "C" void* fn_020b2388(void*, void*) { return 0; }

extern "C" int fn_020b2390(const void*) { return 0; }

extern "C" bool fn_020b2398(void* p) { return true; }

extern "C" void* fn_020b23a0(const void*) { return 0; }

extern "C" bool fn_020b23a8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020b23bc(void*) {}

extern "C" void* fn_020b23c0(const void*, unsigned int) { return 0; }

extern "C" bool fn_020b257c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048726c, data_10487270, data_10014b64, Token,
                            data_10485ed4, data_10486d3c, data_10014b54, Token, data_10485ed0,
                            data_10486d38, data_10014b44);

extern "C" bool fn_020b2584(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
