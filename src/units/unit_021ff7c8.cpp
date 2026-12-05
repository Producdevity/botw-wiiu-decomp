#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_022264f8(void* object, unsigned flags);

extern "C" void fn_021ff4a8(void* object, unsigned flags) {
    teardown::destroy<fn_022264f8, 0, 0>(object, flags);
}

extern "C" bool fn_021ff9f0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021ff9fc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021ffa08(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021ffa14(void* p) { return false; }

extern "C" bool fn_021ffa1c(void* p) { return false; }

extern "C" bool fn_021ffa24(void* p) { return true; }

extern "C" bool fn_021ffa2c(void* p) { return false; }

extern "C" bool fn_021ffa34(void* p) { return false; }

extern "C" bool fn_021ffa3c(void* p) { return true; }

extern "C" void* fn_021ffa48(void*, void*) { return 0; }

extern "C" int fn_021ffa50(const void*) { return 0; }

extern "C" bool fn_021ffa58(void* p) { return true; }

extern "C" void* fn_021ffa60(const void*) { return 0; }

extern "C" bool fn_021ffa68(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021ffa7c(void*) {}

extern "C" void* fn_021ffa80(const void*, unsigned int) { return 0; }

extern "C" bool fn_021ffa88(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10488a6c, data_10488a70, data_100513d8, Pointer,
                            data_104888d4, data_104888d8, data_100513c8, Pointer, data_104888cc,
                            data_104888d0, data_100513b8, Token, data_10485ed4, data_10486d3c,
                            data_100513a8, Token, data_10485ed0, data_10486d38, data_10051398);

extern "C" bool fn_021ffa90(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
