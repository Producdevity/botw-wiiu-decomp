#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02274060(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0227406c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02274078(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02274084(void* p) { return false; }

extern "C" bool fn_0227408c(void* p) { return false; }

extern "C" bool fn_02274094(void* p) { return true; }

extern "C" bool fn_0227409c(void* p) { return false; }

extern "C" bool fn_022740a4(void* p) { return true; }

extern "C" void* fn_022740b0(void*, void*) { return 0; }

extern "C" int fn_022740b8(const void*) { return 0; }

extern "C" bool fn_022740c0(void* p) { return true; }

extern "C" void* fn_022740c8(const void*) { return 0; }

extern "C" bool fn_022740d0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022740e4(void*) {}

extern "C" void* fn_022740e8(const void*, unsigned int) { return 0; }

extern "C" bool fn_022740f0(void*, const void*) { return true; }

extern "C" float fn_022740f8(void* p) { return *(float*)((char*)p + 52); }

DECLARE_RUNTIME_TYPE_CHAIN8(Chain, Token, data_1048932c, data_10489328, data_10069568, Token,
                            data_1048796c, data_10487970, data_10069558, Token, data_10487964,
                            data_10487968, data_10069548, Token, data_1048795c, data_10487960,
                            data_10069538, Token, data_10487388, data_10487384, data_10069528,
                            Token, data_10487130, data_10487158, data_10069518, Pointer,
                            data_10485ed4, data_10486d3c, data_10069508, Token, data_10485ed0,
                            data_10486d38, data_100694f8);

extern "C" bool fn_02274100(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
