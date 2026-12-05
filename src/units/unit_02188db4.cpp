#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02188818(void* p) { return false; }

extern "C" void* fn_02188820(void* p) { return (char*)p + 16; }

extern "C" void fn_02189010(void* object, unsigned flags);

extern "C" void fn_021888e0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02189010, 0, 0>(object, release_flags);
}

extern "C" void fn_021893a0(void*);

extern "C" void fn_030ea2cc(void*);

extern "C" int fn_03794838(void*, void*, void*);

extern "C" void fn_021889b0(void* object) {
    fn_021893a0(object);
    if (fn_03794838(object, 0, 0) != 0) {
        fn_030ea2cc(object);
    }
}

extern "C" bool fn_02188e08(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02188e14(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02188e20(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02188e2c(void* p) { return false; }

extern "C" bool fn_02188e34(void* p) { return false; }

extern "C" bool fn_02188e3c(void* p) { return true; }

extern "C" bool fn_02188e44(void* p) { return false; }

extern "C" bool fn_02188e4c(void* p) { return false; }

extern "C" bool fn_02188e54(void* p) { return true; }

extern "C" void* fn_02188e60(void*, void*) { return 0; }

extern "C" int fn_02188e68(const void*) { return 0; }

extern "C" bool fn_02188e70(void* p) { return true; }

extern "C" void* fn_02188e78(const void*) { return 0; }

extern "C" bool fn_02188e80(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02188e94(void*) {}

extern "C" void* fn_02188e98(const void*, unsigned int) { return 0; }

extern "C" bool fn_02188ea0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104881bc, data_104881b8, data_10039888, Pointer,
                            data_104881b4, data_104881b0, data_10039878, Pointer, data_10485ed4,
                            data_10486d3c, data_10039868, Pointer, data_10485ed0, data_10486d38,
                            data_10039858);

extern "C" bool fn_02188ea8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
