#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_022023fc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02202408(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02202414(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02202420(void* p) { return false; }

extern "C" bool fn_02202428(void* p) { return false; }

extern "C" bool fn_02202430(void* p) { return true; }

extern "C" bool fn_02202438(void* p) { return false; }

extern "C" bool fn_02202440(void* p) { return false; }

extern "C" bool fn_02202448(void* p) { return true; }

extern "C" void* fn_02202454(void*, void*) { return 0; }

extern "C" int fn_0220245c(const void*) { return 0; }

extern "C" bool fn_02202464(void* p) { return true; }

extern "C" void* fn_0220246c(const void*) { return 0; }

extern "C" bool fn_02202474(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02202488(void*) {}

extern "C" void* fn_0220248c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02202494(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104888e4, data_104888e8, data_10051a90, Token,
                            data_10485ed4, data_10486d3c, data_10051a70, Token, data_10485ed0,
                            data_10486d38, data_10051a60);

extern "C" bool fn_0220249c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
