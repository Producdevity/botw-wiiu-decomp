#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02420068(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02420074(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02420080(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0242008c(void* p) { return false; }

extern "C" bool fn_02420094(void* p) { return false; }

extern "C" bool fn_0242009c(void* p) { return true; }

extern "C" bool fn_024200a4(void* p) { return false; }

extern "C" bool fn_024200ac(void* p) { return false; }

extern "C" bool fn_024200b4(void* p) { return true; }

extern "C" void* fn_024200c0(void*, void*) { return 0; }

extern "C" int fn_024200c8(const void*) { return 0; }

extern "C" bool fn_024200d0(void* p) { return true; }

extern "C" void* fn_024200d8(const void*) { return 0; }

extern "C" bool fn_024200e0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_024200f4(void*) {}

extern "C" void* fn_024200f8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02420100(void*, const void*) { return true; }

extern "C" float fn_02420108(void* p) { return *(float*)(*(char**)((char*)p + 24) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048abb4, data_1048abb8, data_100b029c, Pointer,
                            data_104892e0, data_104892e4, data_100b028c, Pointer, data_10485ed4,
                            data_10486d3c, data_100b027c, Pointer, data_10485ed0, data_10486d38,
                            data_100b026c);

extern "C" bool fn_02420114(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
