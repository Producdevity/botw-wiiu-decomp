#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_021426c0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021426cc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021426d8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021426e4(void* p) { return false; }

extern "C" bool fn_021426ec(void* p) { return false; }

extern "C" bool fn_021426f4(void* p) { return true; }

extern "C" bool fn_021426fc(void* p) { return false; }

extern "C" bool fn_02142704(void* p) { return false; }

extern "C" bool fn_0214270c(void* p) { return true; }

extern "C" void* fn_02142718(void*, void*) { return 0; }

extern "C" int fn_02142720(const void*) { return 0; }

extern "C" bool fn_02142728(void* p) { return true; }

extern "C" void* fn_02142730(const void*) { return 0; }

extern "C" bool fn_02142738(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0214274c(void*) {}

extern "C" void* fn_02142750(const void*, unsigned int) { return 0; }

extern "C" bool fn_02142758(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487c74, data_10487c70, data_1002bb78, Token,
                            data_10485ed4, data_10486d3c, data_1002bb58, Token, data_10485ed0,
                            data_10486d38, data_1002bb48);

extern "C" bool fn_02142760(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
