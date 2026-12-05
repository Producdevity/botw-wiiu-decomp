#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_021dbca8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021dbcb4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021dbcc0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021dbccc(void* p) { return false; }

extern "C" bool fn_021dbcd4(void* p) { return false; }

extern "C" bool fn_021dbcdc(void* p) { return true; }

extern "C" bool fn_021dbce4(void* p) { return false; }

extern "C" bool fn_021dbcec(void* p) { return false; }

extern "C" bool fn_021dbcf4(void* p) { return true; }

extern "C" void* fn_021dbd00(void*, void*) { return 0; }

extern "C" int fn_021dbd08(const void*) { return 0; }

extern "C" bool fn_021dbd10(void* p) { return true; }

extern "C" void* fn_021dbd18(const void*) { return 0; }

extern "C" bool fn_021dbd20(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021dbd34(void*) {}

extern "C" void* fn_021dbd38(const void*, unsigned int) { return 0; }

extern "C" bool fn_021dbd40(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104886f4, data_104886f8, data_10048dd8, Pointer,
                            data_10486f4c, data_10486f50, data_10048da0, Pointer, data_10485ed4,
                            data_10486d3c, data_10048d90, Pointer, data_10485ed0, data_10486d38,
                            data_10048d80);

extern "C" bool fn_021dbd48(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
