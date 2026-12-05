#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0231b998(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0231bcc0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0231bccc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0231bcd8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0231bce4(void* p) { return false; }

extern "C" bool fn_0231bcec(void* p) { return false; }

extern "C" bool fn_0231bcf4(void* p) { return true; }

extern "C" bool fn_0231bd00(void* p) { return false; }

extern "C" bool fn_0231bd08(void* p) { return false; }

extern "C" bool fn_0231bd10(void* p) { return true; }

extern "C" void* fn_0231bd1c(void*, void*) { return 0; }

extern "C" int fn_0231bd24(const void*) { return 0; }

extern "C" bool fn_0231bd2c(void* p) { return true; }

extern "C" void* fn_0231bd34(const void*) { return 0; }

extern "C" bool fn_0231bd3c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0231bd50(void*) {}

extern "C" void* fn_0231bd54(const void*, unsigned int) { return 0; }

extern "C" bool fn_0231bd5c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489d88, data_10489d8c, data_1008496c, Token,
                            data_10485ed4, data_10486d3c, data_1008494c, Token, data_10485ed0,
                            data_10486d38, data_1008493c);

extern "C" bool fn_0231bd64(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
