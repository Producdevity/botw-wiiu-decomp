#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_032ca778(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_032ca8b0(void* p) { return true; }

extern "C" void fn_032cbc00(void*) {}

extern "C" bool fn_032cbdcc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032cbdd8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032cbde4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032cbdf0(void* p) { return false; }

extern "C" bool fn_032cbdf8(void* p) { return false; }

extern "C" bool fn_032cbe00(void* p) { return true; }

extern "C" bool fn_032cbe08(void* p) { return false; }

extern "C" bool fn_032cbe10(void* p) { return false; }

extern "C" bool fn_032cbe18(void* p) { return true; }

extern "C" void* fn_032cbe24(void*, void*) { return 0; }

extern "C" int fn_032cbe2c(const void*) { return 0; }

extern "C" bool fn_032cbe34(void* p) { return true; }

extern "C" void* fn_032cbe3c(const void*) { return 0; }

extern "C" bool fn_032cbe44(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032cbe58(void*) {}

extern "C" void* fn_032cbe5c(const void*, unsigned int) { return 0; }

extern "C" bool fn_032cbe64(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104874b0, data_104874bc, data_102a8390, Token,
                            data_10485ed4, data_10486d3c, data_102a8380, Token, data_10485ed0,
                            data_10486d38, data_102a8370);

extern "C" bool fn_032cbe6c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
