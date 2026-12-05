#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02354aa8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02354afc(void*, void*) { return true; }

extern "C" void fn_02354b04(void* object) {
    *(unsigned char*)((char*)object + 20) = 0;
    *(unsigned char*)((char*)object + 21) = 0;
}

extern "C" void fn_02354c08(void*) {}

extern "C" bool fn_02354f88(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02354fcc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02354fd8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02354fe4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02354ff0(void*) { return false; }

extern "C" bool fn_02354ff8(void*) { return false; }

extern "C" bool fn_02355000(void* p) { return true; }

extern "C" bool fn_02355008(void* p) { return false; }

extern "C" bool fn_02355010(void* p) { return false; }

extern "C" bool fn_02355018(void*) { return true; }

extern "C" void fn_02355020(void*) {}

extern "C" void* fn_02355024(void*, void*) { return 0; }

extern "C" int fn_0235502c(const void*) { return 0; }

extern "C" bool fn_02355034(void*, void*, void*) { return true; }

extern "C" void* fn_0235503c(const void*) { return 0; }

extern "C" bool fn_02355044(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02355058(void*) {}

extern "C" void* fn_0235505c(const void*, unsigned int) { return 0; }

extern "C" bool fn_023551f4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a044, data_1048a048, data_1008d054, Token,
                            data_10485ed4, data_10486d3c, data_1008d044, Token, data_10485ed0,
                            data_10486d38, data_1008d034);

extern "C" bool fn_023551fc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
