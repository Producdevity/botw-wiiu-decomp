#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02460668(void* p) { return true; }

extern "C" unsigned data_104c8c28;

extern "C" float data_104c8c2c;

extern "C" float data_104c8c30;

extern "C" unsigned data_104c8c34;

extern "C" const float data_100bbd88;

extern "C" const float data_100bbd8c;

extern "C" void fn_02460af4() {
    data_104c8c28 = 0;
    data_104c8c2c = data_100bbd88;
    data_104c8c30 = data_100bbd8c;
    data_104c8c34 = 0x8004efu;
}

extern "C" bool fn_02460b34(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02460b78(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02460bbc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02460bc8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02460bd4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02460be0(void* p) { return false; }

extern "C" bool fn_02460be8(void* p) { return false; }

extern "C" bool fn_02460bf0(void* p) { return true; }

extern "C" bool fn_02460bf8(void* p) { return false; }

extern "C" bool fn_02460c00(void* p) { return false; }

extern "C" bool fn_02460c08(void* p) { return true; }

extern "C" void* fn_02460c14(void*, void*) { return 0; }

extern "C" int fn_02460c1c(const void*) { return 0; }

extern "C" bool fn_02460c24(void* p) { return true; }

extern "C" void* fn_02460c2c(const void*) { return 0; }

extern "C" bool fn_02460c34(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02460c48(void*) {}

extern "C" void* fn_02460c4c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02460f74(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048afa0, data_1048afa4, data_100bbd5c, Token,
                            data_10485ed4, data_10486d3c, data_100bbd4c, Token, data_10485ed0,
                            data_10486d38, data_100bbd3c);

extern "C" bool fn_02460f7c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
