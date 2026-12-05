#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_023c8560(void* p) { return true; }

extern "C" int fn_023c8574() { return 256; }

extern "C" unsigned fn_023c857c(void* p) { return *(unsigned*)(*(char**)((char*)p + 16) + 0); }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023c8690(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_023c86e4(void* p) { return true; }

extern "C" bool fn_023c9184(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023c9190(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023c919c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023c91a8(void* p) { return false; }

extern "C" bool fn_023c91b0(void* p) { return false; }

extern "C" bool fn_023c91b8(void* p) { return true; }

extern "C" bool fn_023c91c0(void* p) { return false; }

extern "C" bool fn_023c91c8(void* p) { return false; }

extern "C" bool fn_023c91d0(void* p) { return true; }

extern "C" void* fn_023c91dc(void*, void*) { return 0; }

extern "C" int fn_023c91e4(const void*) { return 0; }

extern "C" bool fn_023c91ec(void* p) { return true; }

extern "C" void* fn_023c91f4(const void*) { return 0; }

extern "C" bool fn_023c91fc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023c9210(void*) {}

extern "C" void* fn_023c9214(const void*, unsigned int) { return 0; }

extern "C" bool fn_023c93cc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a714, data_1048a718, data_100a1dec, Token,
                            data_10485ed4, data_10486d3c, data_100a1ddc, Token, data_10485ed0,
                            data_10486d38, data_100a1dcc);

extern "C" bool fn_023c93d4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
