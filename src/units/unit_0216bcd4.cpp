#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0216b5c0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0216b614(void* p) { return true; }

extern "C" bool fn_0216bf1c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0216bf60(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0216bf6c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0216bf78(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0216bf84(void* p) { return false; }

extern "C" bool fn_0216bf8c(void* p) { return false; }

extern "C" bool fn_0216bf94(void* p) { return true; }

extern "C" bool fn_0216bf9c(void* p) { return false; }

extern "C" bool fn_0216bfa4(void* p) { return false; }

extern "C" bool fn_0216bfac(void* p) { return true; }

extern "C" void* fn_0216bfb8(void*, void*) { return 0; }

extern "C" int fn_0216bfc0(const void*) { return 0; }

extern "C" bool fn_0216bfc8(void* p) { return true; }

extern "C" void* fn_0216bfd0(const void*) { return 0; }

extern "C" bool fn_0216bfd8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0216bfec(void*) {}

extern "C" void* fn_0216bff0(const void*, unsigned int) { return 0; }

extern "C" bool fn_0216c188(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487fc0, data_10487fbc, data_1003436c, Token,
                            data_10485ed4, data_10486d3c, data_1003435c, Token, data_10485ed0,
                            data_10486d38, data_1003434c);

extern "C" bool fn_0216c190(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
