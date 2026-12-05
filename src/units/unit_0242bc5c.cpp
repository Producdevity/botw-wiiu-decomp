#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0242b830(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0242b884(void* p) { return true; }

extern "C" unsigned data_104c688c;

extern "C" float data_104c6890;

extern "C" float data_104c6894;

extern "C" unsigned data_104c6898;

extern "C" const float data_100b2d1c;

extern "C" const float data_100b2d20;

extern "C" void fn_0242bc5c() {
    data_104c688c = 0;
    data_104c6890 = data_100b2d1c;
    data_104c6894 = data_100b2d20;
    data_104c6898 = 0x8004efu;
}

extern "C" bool fn_0242bc9c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0242bce0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_0242bd24(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0242bd30(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0242bd3c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0242bd48(void* p) { return false; }

extern "C" bool fn_0242bd50(void* p) { return false; }

extern "C" bool fn_0242bd58(void* p) { return true; }

extern "C" bool fn_0242bd60(void* p) { return false; }

extern "C" bool fn_0242bd68(void* p) { return false; }

extern "C" bool fn_0242bd70(void* p) { return true; }

extern "C" void* fn_0242bd7c(void*, void*) { return 0; }

extern "C" int fn_0242bd84(const void*) { return 0; }

extern "C" bool fn_0242bd8c(void* p) { return true; }

extern "C" void* fn_0242bd94(const void*) { return 0; }

extern "C" bool fn_0242bd9c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0242bdb0(void*) {}

extern "C" void* fn_0242bdb4(const void*, unsigned int) { return 0; }

extern "C" bool fn_0242c0dc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048acbc, data_1048acc0, data_100b2cf0, Token,
                            data_10485ed4, data_10486d3c, data_100b2ce0, Token, data_10485ed0,
                            data_10486d38, data_100b2cd0);

extern "C" bool fn_0242c0e4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
