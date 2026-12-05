#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_020860c0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020860cc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020860d8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020860e4(void* p) { return false; }

extern "C" bool fn_020860ec(void* p) { return true; }

extern "C" bool fn_020860f4(void* p) { return false; }

extern "C" bool fn_020860fc(void* p) { return false; }

extern "C" void* fn_02086108(void*, void*) { return 0; }

extern "C" int fn_02086110(const void*) { return 0; }

extern "C" bool fn_02086118(void* p) { return true; }

extern "C" void* fn_02086120(const void*) { return 0; }

extern "C" bool fn_02086128(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0208613c(void*) {}

extern "C" void* fn_02086140(const void*, unsigned int) { return 0; }

extern "C" bool fn_02086148(void*, const void*) { return true; }

extern "C" unsigned char data_10549fec[];

extern "C" void* fn_02086230() { return data_10549fec; }

extern "C" void* fn_0208623c() { return data_10549fec; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487070, data_10487074, data_1000f930, Token,
                            data_10485ed4, data_10486d3c, data_1000f8d0, Token, data_10485ed0,
                            data_10486d38, data_1000f8c0);

extern "C" bool fn_02086248(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
