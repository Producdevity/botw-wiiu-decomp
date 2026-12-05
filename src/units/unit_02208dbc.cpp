#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02208854(void* object, unsigned flags) {
    if (object) {
        fn_0378da14(static_cast<unsigned char*>(object) + 0x34);
        fn_030eb73c(static_cast<unsigned char*>(object) + 4, 2);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_022088b0(void* p) { return true; }

extern "C" void fn_022088b8(void* p) { *((unsigned char*)p + 11) |= 4; }

extern "C" bool fn_02209020(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0220902c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02209038(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02209044(void* p) { return false; }

extern "C" bool fn_0220904c(void* p) { return false; }

extern "C" bool fn_02209054(void* p) { return true; }

extern "C" bool fn_0220905c(void* p) { return false; }

extern "C" bool fn_02209064(void* p) { return false; }

extern "C" bool fn_0220906c(void* p) { return true; }

extern "C" void* fn_02209078(void*, void*) { return 0; }

extern "C" int fn_02209080(const void*) { return 0; }

extern "C" bool fn_02209088(void* p) { return true; }

extern "C" void* fn_02209090(const void*) { return 0; }

extern "C" bool fn_02209098(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022090ac(void*) {}

extern "C" void* fn_022090b0(const void*, unsigned int) { return 0; }

extern "C" bool fn_022090b8(void*, const void*) { return true; }

extern "C" void* fn_022090c0(void* p) { return (char*)p + 16; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488b14, data_10488b10, data_10053484, Token,
                            data_10485ed4, data_10486d3c, data_10053434, Token, data_10485ed0,
                            data_10486d38, data_10053424);

extern "C" bool fn_022090c8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
