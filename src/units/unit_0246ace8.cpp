#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_022316e4(void* object, unsigned flags);

extern "C" void fn_0246aa08(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_022316e4, 0, 0>(object, release_flags);
}

extern "C" bool fn_0246ad3c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0246ad48(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0246ad54(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0246ad60(void* p) { return false; }

extern "C" bool fn_0246ad68(void* p) { return false; }

extern "C" bool fn_0246ad70(void* p) { return true; }

extern "C" bool fn_0246ad78(void* p) { return false; }

extern "C" bool fn_0246ad80(void* p) { return false; }

extern "C" bool fn_0246ad88(void* p) { return true; }

extern "C" void* fn_0246ad94(void*, void*) { return 0; }

extern "C" int fn_0246ad9c(const void*) { return 0; }

extern "C" bool fn_0246ada4(void* p) { return true; }

extern "C" void* fn_0246adac(const void*) { return 0; }

extern "C" bool fn_0246adb4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0246adc8(void*) {}

extern "C" void* fn_0246adcc(const void*, unsigned int) { return 0; }

extern "C" bool fn_0246add4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048b038, data_1048b03c, data_100bda5c, Pointer,
                            data_10487928, data_10487924, data_100bda4c, Pointer, data_10487920,
                            data_1048791c, data_100bda3c, Token, data_10485ed4, data_10486d3c,
                            data_100bda2c, Token, data_10485ed0, data_10486d38, data_100bda1c);

extern "C" bool fn_0246addc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
