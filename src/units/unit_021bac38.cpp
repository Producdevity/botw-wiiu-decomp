#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021ba784(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021ba7d8(void* p) { return true; }

extern "C" unsigned data_104a9634;

extern "C" float data_104a9638;

extern "C" float data_104a963c;

extern "C" unsigned data_104a9640;

extern "C" const float data_10041f0c;

extern "C" const float data_10041f10;

extern "C" void fn_021bac38() {
    data_104a9634 = 0;
    data_104a9638 = data_10041f0c;
    data_104a963c = data_10041f10;
    data_104a9640 = 0x8004efu;
}

extern "C" bool fn_021bac78(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_021bacbc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021bacc8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021bacd4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021bace0(void* p) { return false; }

extern "C" bool fn_021bace8(void* p) { return false; }

extern "C" bool fn_021bacf0(void* p) { return true; }

extern "C" bool fn_021bacf8(void* p) { return false; }

extern "C" bool fn_021bad00(void* p) { return false; }

extern "C" bool fn_021bad08(void* p) { return true; }

extern "C" void* fn_021bad14(void*, void*) { return 0; }

extern "C" int fn_021bad1c(const void*) { return 0; }

extern "C" bool fn_021bad24(void* p) { return true; }

extern "C" void* fn_021bad2c(const void*) { return 0; }

extern "C" bool fn_021bad34(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021bad48(void*) {}

extern "C" void* fn_021bad4c(const void*, unsigned int) { return 0; }

extern "C" bool fn_021baee4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104884e0, data_104884e4, data_10041ee0, Token,
                            data_10485ed4, data_10486d3c, data_10041ed0, Token, data_10485ed0,
                            data_10486d38, data_10041ec0);

extern "C" bool fn_021baeec(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
