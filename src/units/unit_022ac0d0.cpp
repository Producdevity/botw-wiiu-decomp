#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022abb40(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_022abb94(void* p) { return true; }

extern "C" unsigned data_104b368c;

extern "C" float data_104b3690;

extern "C" float data_104b3694;

extern "C" unsigned data_104b3698;

extern "C" const float data_10072638;

extern "C" const float data_1007263c;

extern "C" void fn_022ac0d0() {
    data_104b368c = 0;
    data_104b3690 = data_10072638;
    data_104b3694 = data_1007263c;
    data_104b3698 = 0x8004efu;
}

extern "C" bool fn_022ac110(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_022ac154(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_022ac198(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_022ac1dc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022ac1e8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022ac1f4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022ac200(void* p) { return false; }

extern "C" bool fn_022ac208(void* p) { return false; }

extern "C" bool fn_022ac210(void* p) { return true; }

extern "C" bool fn_022ac218(void* p) { return false; }

extern "C" bool fn_022ac220(void* p) { return false; }

extern "C" bool fn_022ac228(void* p) { return true; }

extern "C" void* fn_022ac234(void*, void*) { return 0; }

extern "C" int fn_022ac23c(const void*) { return 0; }

extern "C" bool fn_022ac244(void* p) { return true; }

extern "C" void* fn_022ac24c(const void*) { return 0; }

extern "C" bool fn_022ac254(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022ac268(void*) {}

extern "C" void* fn_022ac26c(const void*, unsigned int) { return 0; }

extern "C" bool fn_022ac724(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104896b8, data_104896bc, data_10072608, Token,
                            data_10485ed4, data_10486d3c, data_100725f8, Token, data_10485ed0,
                            data_10486d38, data_100725e8);

extern "C" bool fn_022ac72c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
