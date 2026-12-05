#include "botw/virtual_callback_forwarding.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_03260bd8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03260be4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03260bf0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_03260bfc(void* p) { return false; }

extern "C" bool fn_03260c04(void* p) { return false; }

extern "C" bool fn_03260c0c(void* p) { return true; }

extern "C" bool fn_03260c14(void* p) { return true; }

extern "C" bool fn_03260c1c(void* p) { return false; }

extern "C" bool fn_03260c24(void* p) { return false; }

extern "C" bool fn_03260c2c(void* p) { return true; }

extern "C" void* fn_03260c38(void*, void*) { return 0; }

extern "C" int fn_03260c40(const void*) { return 0; }

extern "C" bool fn_03260c48(void* p) { return true; }

extern "C" void* fn_03260c50(const void*) { return 0; }

extern "C" bool fn_03260c58(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_03260c6c(void*) {}

extern "C" void* fn_03260c70(const void*, unsigned int) { return 0; }

extern "C" bool fn_03260c78(void*, const void*) { return true; }

extern "C" void fn_0325f420(void* object, unsigned flags);

extern "C" void fn_03260d14(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0325f420, 0, 0>(object, release_flags);
}

extern "C" unsigned data_1054c8d0;

extern "C" float data_1054c8d4;

extern "C" float data_1054c8d8;

extern "C" unsigned data_1054c8dc;

extern "C" const float data_102999d8;

extern "C" const float data_102999dc;

extern "C" void fn_03260fc4() {
    data_1054c8d0 = 0;
    data_1054c8d4 = data_102999d8;
    data_1054c8d8 = data_102999dc;
    data_1054c8dc = 0x8004efu;
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048fbd4, data_10492900, data_102999bc, Pointer,
                            data_1048fbc0, data_104928f8, data_102999ac, Pointer, data_10485ed4,
                            data_10486d3c, data_1029999c, Pointer, data_10485ed0, data_10486d38,
                            data_1029998c);

extern "C" bool fn_03261004(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
