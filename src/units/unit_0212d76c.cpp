#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0212bcac(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0212bd00(void* p) { return true; }

extern "C" bool fn_0212d9b4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0212d9f8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_0212da3c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0212da80(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_0212dac4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_0212db08(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0212db14(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0212db20(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0212db2c(void* p) { return false; }

extern "C" bool fn_0212db34(void* p) { return false; }

extern "C" bool fn_0212db3c(void* p) { return true; }

extern "C" bool fn_0212db44(void* p) { return false; }

extern "C" bool fn_0212db4c(void* p) { return false; }

extern "C" bool fn_0212db54(void* p) { return true; }

extern "C" void* fn_0212db60(void*, void*) { return 0; }

extern "C" int fn_0212db68(const void*) { return 0; }

extern "C" bool fn_0212db70(void* p) { return true; }

extern "C" void* fn_0212db78(const void*) { return 0; }

extern "C" bool fn_0212db80(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0212db94(void*) {}

extern "C" void* fn_0212db98(const void*, unsigned int) { return 0; }

extern "C" bool fn_0212e370(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487aa8, data_10487adc, data_10028258, Token,
                            data_10485ed4, data_10486d3c, data_100281f8, Token, data_10485ed0,
                            data_10486d38, data_100281e8);

extern "C" bool fn_0212e378(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
