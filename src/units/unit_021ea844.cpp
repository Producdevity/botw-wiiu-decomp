#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021ea544(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021ea598(void* p) { return true; }

extern "C" void fn_021ea5a0(void* p) { *((unsigned char*)p + 11) |= 4; }

extern "C" bool fn_021ea898(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021ea8a4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021ea8b0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021ea8bc(void* p) { return false; }

extern "C" bool fn_021ea8c4(void* p) { return false; }

extern "C" bool fn_021ea8cc(void* p) { return true; }

extern "C" bool fn_021ea8d4(void* p) { return false; }

extern "C" bool fn_021ea8dc(void* p) { return false; }

extern "C" bool fn_021ea8e4(void* p) { return true; }

extern "C" void* fn_021ea8f0(void*, void*) { return 0; }

extern "C" int fn_021ea8f8(const void*) { return 0; }

extern "C" bool fn_021ea900(void* p) { return true; }

extern "C" void* fn_021ea908(const void*) { return 0; }

extern "C" bool fn_021ea910(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021ea924(void*) {}

extern "C" void* fn_021ea928(const void*, unsigned int) { return 0; }

extern "C" bool fn_021ea930(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488888, data_10488884, data_1004cc54, Token,
                            data_10485ed4, data_10486d3c, data_1004cc44, Token, data_10485ed0,
                            data_10486d38, data_1004cc34);

extern "C" bool fn_021ea938(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
