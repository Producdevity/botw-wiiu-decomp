#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_032cf9cc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032cf9d8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032cf9e4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032cf9f0(void* p) { return false; }

extern "C" bool fn_032cf9f8(void* p) { return false; }

extern "C" bool fn_032cfa00(void* p) { return true; }

extern "C" bool fn_032cfa08(void* p) { return false; }

extern "C" bool fn_032cfa10(void* p) { return false; }

extern "C" bool fn_032cfa18(void* p) { return true; }

extern "C" void* fn_032cfa24(void*, void*) { return 0; }

extern "C" int fn_032cfa2c(const void*) { return 0; }

extern "C" bool fn_032cfa34(void* p) { return true; }

extern "C" void* fn_032cfa3c(const void*) { return 0; }

extern "C" bool fn_032cfa44(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032cfa58(void*) {}

extern "C" void* fn_032cfa5c(const void*, unsigned int) { return 0; }

extern "C" bool fn_032cfa64(void*, const void*) { return true; }

extern "C" bool fn_032cfbe8(void* p) { return true; }

extern "C" void fn_032d0290() {}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fde8, data_10492cfc, data_102a8de8, Token,
                            data_10485ed4, data_10486d3c, data_102a8db8, Token, data_10485ed0,
                            data_10486d38, data_102a8da8);

extern "C" bool fn_032d0314(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" unsigned char data_1054d390[];

extern "C" void* fn_032d04c4() { return data_1054d390; }

extern "C" unsigned char data_1054d39c[];

extern "C" void* fn_032d04d0() { return data_1054d39c; }

extern "C" bool fn_032d04dc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032d04e8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032d04f4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032d0500(void* p) { return false; }

extern "C" bool fn_032d0508(void* p) { return false; }

extern "C" bool fn_032d0510(void* p) { return true; }

extern "C" bool fn_032d0518(void* p) { return false; }

extern "C" bool fn_032d0520(void* p) { return false; }

extern "C" bool fn_032d0528(void* p) { return true; }

extern "C" void* fn_032d0534(void*, void*) { return 0; }

extern "C" int fn_032d053c(const void*) { return 0; }

extern "C" bool fn_032d0544(void* p) { return true; }

extern "C" void* fn_032d054c(const void*) { return 0; }

extern "C" bool fn_032d0554(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032d0568(void*) {}

extern "C" void* fn_032d056c(const void*, unsigned int) { return 0; }

extern "C" bool fn_032d0574(void*, const void*) { return true; }
