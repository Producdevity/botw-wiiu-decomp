#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_021cf69c(void* p) { return false; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021cf6a4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_021cf8c8(void* p) { return true; }

extern "C" bool fn_021d02b0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021d02bc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021d02c8(void* p) { return false; }

extern "C" bool fn_021d02d0(void* p) { return false; }

extern "C" bool fn_021d02d8(void* p) { return true; }

extern "C" bool fn_021d02e0(void* p) { return false; }

extern "C" bool fn_021d02e8(void* p) { return false; }

extern "C" bool fn_021d02f0(void* p) { return true; }

extern "C" void* fn_021d02fc(void*, void*) { return 0; }

extern "C" int fn_021d0304(const void*) { return 0; }

extern "C" bool fn_021d030c(void* p) { return true; }

extern "C" void* fn_021d0314(const void*) { return 0; }

extern "C" bool fn_021d031c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021d0330(void*) {}

extern "C" void* fn_021d0334(const void*, unsigned int) { return 0; }

extern "C" bool fn_021d033c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486f1c, data_10486f20, data_10045e20, Token,
                            data_10485ed4, data_10486d3c, data_10045de8, Token, data_10485ed0,
                            data_10486d38, data_10045dd8);

extern "C" bool fn_021d0344(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
