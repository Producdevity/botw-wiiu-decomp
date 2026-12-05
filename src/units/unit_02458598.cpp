#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_024579bc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02457aac(void* p) { return true; }

extern "C" unsigned data_104c882c;

extern "C" float data_104c8830;

extern "C" float data_104c8834;

extern "C" unsigned data_104c8838;

extern "C" const float data_100ba344;

extern "C" const float data_100ba348;

extern "C" void fn_02458598() {
    data_104c882c = 0;
    data_104c8830 = data_100ba344;
    data_104c8834 = data_100ba348;
    data_104c8838 = 0x8004efu;
}

extern "C" bool fn_024585d8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_0245861c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02458660(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0245866c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02458678(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02458684(void* p) { return false; }

extern "C" bool fn_0245868c(void* p) { return false; }

extern "C" bool fn_0245869c(void* p) { return false; }

extern "C" bool fn_024586a4(void* p) { return false; }

extern "C" bool fn_024586ac(void* p) { return true; }

extern "C" void* fn_024586b8(void*, void*) { return 0; }

extern "C" int fn_024586c0(const void*) { return 0; }

extern "C" bool fn_024586c8(void* p) { return true; }

extern "C" void* fn_024586d0(const void*) { return 0; }

extern "C" bool fn_024586d8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_024586ec(void*) {}

extern "C" void* fn_024586f0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02458bcc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048af08, data_1048af04, data_100ba2bc, Token,
                            data_10485ed4, data_10486d3c, data_100ba2ac, Token, data_10485ed0,
                            data_10486d38, data_100ba29c);

extern "C" bool fn_02458bd4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
