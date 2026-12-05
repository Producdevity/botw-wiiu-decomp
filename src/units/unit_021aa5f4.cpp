#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021aa060(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_021aa210(void* p) { return true; }

extern "C" bool fn_021aa808(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021aa814(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021aa820(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021aa82c(void* p) { return false; }

extern "C" bool fn_021aa834(void* p) { return false; }

extern "C" bool fn_021aa844(void* p) { return false; }

extern "C" bool fn_021aa84c(void* p) { return false; }

extern "C" bool fn_021aa854(void* p) { return true; }

extern "C" void* fn_021aa860(void*, void*) { return 0; }

extern "C" int fn_021aa868(const void*) { return 0; }

extern "C" bool fn_021aa870(void* p) { return true; }

extern "C" void* fn_021aa878(const void*) { return 0; }

extern "C" bool fn_021aa880(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021aa894(void*) {}

extern "C" void* fn_021aa898(const void*, unsigned int) { return 0; }

extern "C" bool fn_021aaa54(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104883e4, data_104883e8, data_1003f008, Token,
                            data_10485ed4, data_10486d3c, data_1003eff8, Token, data_10485ed0,
                            data_10486d38, data_1003efe8);

extern "C" bool fn_021aaa5c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
