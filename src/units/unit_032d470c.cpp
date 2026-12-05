#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_032d3604(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_032d3658(void* p) { return true; }

extern "C" bool fn_032d4760(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032d476c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032d4778(void* p) { return false; }

extern "C" bool fn_032d4780(void* p) { return false; }

extern "C" bool fn_032d4788(void* p) { return true; }

extern "C" bool fn_032d4790(void* p) { return false; }

extern "C" bool fn_032d4798(void* p) { return false; }

extern "C" bool fn_032d47a0(void* p) { return true; }

extern "C" void* fn_032d47ac(void*, void*) { return 0; }

extern "C" int fn_032d47b4(const void*) { return 0; }

extern "C" bool fn_032d47bc(void* p) { return true; }

extern "C" void* fn_032d47c4(const void*) { return 0; }

extern "C" bool fn_032d47cc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032d47e0(void*) {}

extern "C" void* fn_032d47e4(const void*, unsigned int) { return 0; }

extern "C" bool fn_032d47ec(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104874d8, data_104874dc, data_102a95f8, Token,
                            data_10485ed4, data_10486d3c, data_102a95e8, Token, data_10485ed0,
                            data_10486d38, data_102a95d8);

extern "C" bool fn_032d47f4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
