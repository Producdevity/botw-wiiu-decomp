#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02455068(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_024551d4(void* p) { return true; }

extern "C" unsigned data_104c87f8;

extern "C" float data_104c87fc;

extern "C" float data_104c8800;

extern "C" unsigned data_104c8804;

extern "C" const float data_100b9e54;

extern "C" const float data_100b9e58;

extern "C" void fn_02455e40() {
    data_104c87f8 = 0;
    data_104c87fc = data_100b9e54;
    data_104c8800 = data_100b9e58;
    data_104c8804 = 0x8004efu;
}

extern "C" bool fn_02455e80(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02455ec4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02455f08(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02455f14(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02455f20(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02455f2c(void* p) { return false; }

extern "C" bool fn_02455f34(void* p) { return false; }

extern "C" bool fn_02455f44(void* p) { return false; }

extern "C" bool fn_02455f4c(void* p) { return false; }

extern "C" bool fn_02455f54(void* p) { return true; }

extern "C" void* fn_02455f60(void*, void*) { return 0; }

extern "C" int fn_02455f68(const void*) { return 0; }

extern "C" bool fn_02455f70(void* p) { return true; }

extern "C" void* fn_02455f78(const void*) { return 0; }

extern "C" bool fn_02455f80(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02455f94(void*) {}

extern "C" void* fn_02455f98(const void*, unsigned int) { return 0; }

extern "C" bool fn_02456474(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048aef0, data_1048aeec, data_100b9da8, Token,
                            data_10485ed4, data_10486d3c, data_100b9d98, Token, data_10485ed0,
                            data_10486d38, data_100b9d88);

extern "C" bool fn_0245647c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
