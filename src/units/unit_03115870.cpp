#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_03115f88(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_03115fcc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03115fd8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03115fe4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_03115ff0(void* p) { return false; }

extern "C" bool fn_03115ff8(void* p) { return false; }

extern "C" bool fn_03116000(void* p) { return true; }

extern "C" bool fn_03116008(void* p) { return false; }

extern "C" bool fn_03116010(void* p) { return false; }

extern "C" bool fn_03116018(void* p) { return true; }

extern "C" void* fn_03116024(void*, void*) { return 0; }

extern "C" int fn_0311602c(const void*) { return 0; }

extern "C" bool fn_03116034(void* p) { return true; }

extern "C" void* fn_0311603c(const void*) { return 0; }

extern "C" bool fn_03116044(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_03116058(void*) {}

extern "C" void* fn_0311605c(const void*, unsigned int) { return 0; }

extern "C" bool fn_031161f4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fe04, data_104925ec, data_10281e40, Token,
                            data_10485ed4, data_10486d3c, data_10281e30, Token, data_10485ed0,
                            data_10486d38, data_10281e20);

extern "C" bool fn_031161fc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
