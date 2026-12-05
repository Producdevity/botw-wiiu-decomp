#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022ca254(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_022ca2a8(void*, void*) { return true; }

extern "C" float data_10076450;

extern "C" void fn_022ca2b0(void* object) { *(float*)((char*)object + 24) = data_10076450; }

extern "C" void fn_022ca350(void*) {}

extern "C" bool fn_022ca700(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_022ca744(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022ca750(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022ca75c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022ca768(void*) { return false; }

extern "C" bool fn_022ca770(void*) { return false; }

extern "C" bool fn_022ca778(void* p) { return true; }

extern "C" bool fn_022ca780(void* p) { return false; }

extern "C" bool fn_022ca788(void* p) { return false; }

extern "C" bool fn_022ca790(void*) { return true; }

extern "C" void fn_022ca798(void*) {}

extern "C" void* fn_022ca79c(void*, void*) { return 0; }

extern "C" int fn_022ca7a4(const void*) { return 0; }

extern "C" bool fn_022ca7ac(void*, void*, void*) { return true; }

extern "C" void* fn_022ca7b4(const void*) { return 0; }

extern "C" bool fn_022ca7bc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022ca7d0(void*) {}

extern "C" void* fn_022ca7d4(const void*, unsigned int) { return 0; }

extern "C" bool fn_022ca96c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489890, data_10489894, data_10076440, Token,
                            data_10485ed4, data_10486d3c, data_10076430, Token, data_10485ed0,
                            data_10486d38, data_10076420);

extern "C" bool fn_022ca974(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
