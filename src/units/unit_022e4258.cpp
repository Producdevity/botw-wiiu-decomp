#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_022e3914(void* p) { return true; }

extern "C" bool fn_022e42ac(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022e42b8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022e42c4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022e42d0(void* p) { return false; }

extern "C" bool fn_022e42d8(void* p) { return false; }

extern "C" bool fn_022e42e0(void* p) { return true; }

extern "C" bool fn_022e42e8(void* p) { return false; }

extern "C" bool fn_022e42f0(void* p) { return false; }

extern "C" bool fn_022e42f8(void* p) { return true; }

extern "C" void* fn_022e4304(void*, void*) { return 0; }

extern "C" int fn_022e430c(const void*) { return 0; }

extern "C" bool fn_022e4314(void* p) { return true; }

extern "C" void* fn_022e431c(const void*) { return 0; }

extern "C" bool fn_022e4324(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022e4338(void*) {}

extern "C" void* fn_022e433c(const void*, unsigned int) { return 0; }

extern "C" bool fn_022e4344(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489970, data_1048996c, data_1007958c, Token,
                            data_10485ed4, data_10486d3c, data_1007957c, Token, data_10485ed0,
                            data_10486d38, data_1007956c);

extern "C" bool fn_022e434c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
