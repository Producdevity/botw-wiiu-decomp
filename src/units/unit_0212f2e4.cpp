#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0212e5d0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0212e624(void* p) { return true; }

extern "C" float fn_0212e88c(float value) { return value * value; }

extern "C" bool fn_0212f338(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0212f344(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0212f350(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0212f35c(void* p) { return false; }

extern "C" bool fn_0212f364(void* p) { return false; }

extern "C" bool fn_0212f36c(void* p) { return true; }

extern "C" bool fn_0212f374(void* p) { return false; }

extern "C" bool fn_0212f37c(void* p) { return false; }

extern "C" bool fn_0212f384(void* p) { return true; }

extern "C" void* fn_0212f390(void*, void*) { return 0; }

extern "C" int fn_0212f398(const void*) { return 0; }

extern "C" bool fn_0212f3a0(void* p) { return true; }

extern "C" void* fn_0212f3a8(const void*) { return 0; }

extern "C" bool fn_0212f3b0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0212f3c4(void*) {}

extern "C" void* fn_0212f3c8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0212f3d0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487aec, data_10487ae8, data_10028550, Token,
                            data_10485ed4, data_10486d3c, data_10028540, Token, data_10485ed0,
                            data_10486d38, data_10028530);

extern "C" bool fn_0212f3d8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
