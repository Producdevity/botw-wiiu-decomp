#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021c14b0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021c1504(void* p) { return true; }

extern "C" unsigned data_104a9834;

extern "C" float data_104a9838;

extern "C" float data_104a983c;

extern "C" unsigned data_104a9840;

extern "C" const float data_100432bc;

extern "C" const float data_100432c0;

extern "C" void fn_021c1a7c() {
    data_104a9834 = 0;
    data_104a9838 = data_100432bc;
    data_104a983c = data_100432c0;
    data_104a9840 = 0x8004efu;
}

extern "C" bool fn_021c1abc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_021c1b00(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_021c1b44(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021c1b50(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021c1b5c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021c1b68(void* p) { return false; }

extern "C" bool fn_021c1b70(void* p) { return false; }

extern "C" bool fn_021c1b78(void* p) { return true; }

extern "C" bool fn_021c1b80(void* p) { return false; }

extern "C" bool fn_021c1b88(void* p) { return false; }

extern "C" bool fn_021c1b90(void* p) { return true; }

extern "C" void* fn_021c1b9c(void*, void*) { return 0; }

extern "C" int fn_021c1ba4(const void*) { return 0; }

extern "C" bool fn_021c1bac(void* p) { return true; }

extern "C" void* fn_021c1bb4(const void*) { return 0; }

extern "C" bool fn_021c1bbc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021c1bd0(void*) {}

extern "C" void* fn_021c1bd4(const void*, unsigned int) { return 0; }

extern "C" bool fn_021c1efc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488558, data_1048855c, data_10043280, Token,
                            data_10485ed4, data_10486d3c, data_10043270, Token, data_10485ed0,
                            data_10486d38, data_10043260);

extern "C" bool fn_021c1f04(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
