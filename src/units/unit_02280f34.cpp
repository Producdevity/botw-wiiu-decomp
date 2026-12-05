#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02280790(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_022807e4(void* p) { return true; }

extern "C" unsigned data_104b2888;

extern "C" float data_104b288c;

extern "C" float data_104b2890;

extern "C" unsigned data_104b2894;

extern "C" const float data_1006bf80;

extern "C" const float data_1006bf84;

extern "C" void fn_02280f34() {
    data_104b2888 = 0;
    data_104b288c = data_1006bf80;
    data_104b2890 = data_1006bf84;
    data_104b2894 = 0x8004efu;
}

extern "C" bool fn_02280f74(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02280fb8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02280fc4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02280fd0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02280fdc(void* p) { return false; }

extern "C" bool fn_02280fe4(void* p) { return false; }

extern "C" bool fn_02280fec(void* p) { return true; }

extern "C" bool fn_02280ff4(void* p) { return false; }

extern "C" bool fn_02280ffc(void* p) { return false; }

extern "C" bool fn_02281004(void* p) { return true; }

extern "C" void* fn_02281010(void*, void*) { return 0; }

extern "C" int fn_02281018(const void*) { return 0; }

extern "C" bool fn_02281020(void* p) { return true; }

extern "C" void* fn_02281028(const void*) { return 0; }

extern "C" bool fn_02281030(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02281044(void*) {}

extern "C" void* fn_02281048(const void*, unsigned int) { return 0; }

extern "C" bool fn_022811e0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10487468, data_1048746c, data_1006beb8, Pointer,
                            data_10487388, data_10487384, data_1006bea8, Pointer, data_10487130,
                            data_10487158, data_1006be98, Token, data_10485ed4, data_10486d3c,
                            data_1006be88, Token, data_10485ed0, data_10486d38, data_1006be78);

extern "C" bool fn_022811e8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
