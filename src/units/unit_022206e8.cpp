#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02220338(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0222038c(void* p) { return true; }

extern "C" void fn_02220394(void* p) { *((unsigned char*)p + 11) |= 4; }

extern "C" bool fn_0222073c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02220748(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02220754(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02220760(void* p) { return false; }

extern "C" bool fn_02220768(void* p) { return false; }

extern "C" bool fn_02220770(void* p) { return true; }

extern "C" bool fn_02220778(void* p) { return false; }

extern "C" bool fn_02220780(void* p) { return false; }

extern "C" bool fn_02220788(void* p) { return true; }

extern "C" void* fn_02220794(void*, void*) { return 0; }

extern "C" int fn_0222079c(const void*) { return 0; }

extern "C" bool fn_022207a4(void* p) { return true; }

extern "C" void* fn_022207ac(const void*) { return 0; }

extern "C" bool fn_022207b4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022207c8(void*) {}

extern "C" void* fn_022207cc(const void*, unsigned int) { return 0; }

extern "C" bool fn_022207d4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488dd4, data_10488dd8, data_10059920, Token,
                            data_10485ed4, data_10486d3c, data_10059910, Token, data_10485ed0,
                            data_10486d38, data_10059900);

extern "C" bool fn_022207dc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
