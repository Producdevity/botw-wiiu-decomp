#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02116154(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char* fn_021161a8(unsigned char* object) { return object + 16; }

extern "C" void* fn_021161b0(void* p) { return (char*)p + 28; }

extern "C" unsigned char* fn_021161b8(unsigned char* object) { return object + 40; }

extern "C" bool fn_021161c0(void* p) { return true; }

extern "C" bool fn_02117208(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02117214(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02117220(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0211722c(void* p) { return false; }

extern "C" bool fn_02117234(void* p) { return false; }

extern "C" bool fn_0211723c(void* p) { return true; }

extern "C" bool fn_02117244(void* p) { return false; }

extern "C" bool fn_0211724c(void* p) { return false; }

extern "C" bool fn_02117254(void* p) { return true; }

extern "C" void* fn_02117260(void*, void*) { return 0; }

extern "C" int fn_02117268(const void*) { return 0; }

extern "C" bool fn_02117270(void* p) { return true; }

extern "C" void* fn_02117278(const void*) { return 0; }

extern "C" bool fn_02117280(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02117294(void*) {}

extern "C" void* fn_02117298(const void*, unsigned int) { return 0; }

extern "C" bool fn_021172a0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104879e0, data_104879dc, data_100255a0, Token,
                            data_10485ed4, data_10486d3c, data_10025590, Token, data_10485ed0,
                            data_10486d38, data_10025580);

extern "C" bool fn_021172a8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
