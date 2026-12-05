#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022f3c48(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_022f4478(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022f4484(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022f4490(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022f449c(void* p) { return false; }

extern "C" bool fn_022f44a4(void* p) { return false; }

extern "C" bool fn_022f44ac(void* p) { return true; }

extern "C" bool fn_022f44b4(void* p) { return false; }

extern "C" bool fn_022f44bc(void* p) { return false; }

extern "C" bool fn_022f44c4(void* p) { return true; }

extern "C" void* fn_022f44d0(void*, void*) { return 0; }

extern "C" int fn_022f44d8(const void*) { return 0; }

extern "C" bool fn_022f44e0(void* p) { return true; }

extern "C" void* fn_022f44e8(const void*) { return 0; }

extern "C" bool fn_022f44f0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022f4504(void*) {}

extern "C" void* fn_022f4508(const void*, unsigned int) { return 0; }

extern "C" bool fn_022f4510(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489a44, data_10489a40, data_1007bcb8, Token,
                            data_10485ed4, data_10486d3c, data_1007bca8, Token, data_10485ed0,
                            data_10486d38, data_1007bc98);

extern "C" bool fn_022f4518(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
