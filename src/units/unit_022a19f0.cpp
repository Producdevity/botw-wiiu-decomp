#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned data_104b2c70;

extern "C" float data_104b2c74;

extern "C" float data_104b2c78;

extern "C" unsigned data_104b2c7c;

extern "C" const float data_10070884;

extern "C" const float data_10070888;

extern "C" void fn_022a19f0() {
    data_104b2c70 = 0;
    data_104b2c74 = data_10070884;
    data_104b2c78 = data_10070888;
    data_104b2c7c = 0x8004efu;
}

extern "C" bool fn_022a1a30(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022a1a3c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022a1a48(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022a1a54(void* p) { return false; }

extern "C" bool fn_022a1a5c(void* p) { return false; }

extern "C" bool fn_022a1a64(void* p) { return true; }

extern "C" bool fn_022a1a6c(void* p) { return true; }

extern "C" bool fn_022a1a74(void* p) { return false; }

extern "C" bool fn_022a1a7c(void* p) { return false; }

extern "C" bool fn_022a1a84(void* p) { return true; }

extern "C" void* fn_022a1a90(void*, void*) { return 0; }

extern "C" int fn_022a1a98(const void*) { return 0; }

extern "C" bool fn_022a1aa0(void* p) { return true; }

extern "C" void* fn_022a1aa8(const void*) { return 0; }

extern "C" bool fn_022a1ab0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022a1ac4(void*) {}

extern "C" void* fn_022a1ac8(const void*, unsigned int) { return 0; }

extern "C" bool fn_022a1ad0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489600, data_10489604, data_10070828, Token,
                            data_10485ed4, data_10486d3c, data_10070818, Token, data_10485ed0,
                            data_10486d38, data_10070808);

extern "C" bool fn_022a1ad8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
