#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020c2b00(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_020c2b54(void* p) { return true; }

extern "C" unsigned data_1049d594;

extern "C" float data_1049d598;

extern "C" float data_1049d59c;

extern "C" unsigned data_1049d5a0;

extern "C" const float data_10017220;

extern "C" const float data_10017224;

extern "C" void fn_020c3258() {
    data_1049d594 = 0;
    data_1049d598 = data_10017220;
    data_1049d59c = data_10017224;
    data_1049d5a0 = 0x8004efu;
}

extern "C" bool fn_020c3298(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_020c32dc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020c32e8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020c32f4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020c3300(void* p) { return false; }

extern "C" bool fn_020c3308(void* p) { return false; }

extern "C" bool fn_020c3310(void* p) { return true; }

extern "C" bool fn_020c3318(void* p) { return false; }

extern "C" bool fn_020c3320(void* p) { return false; }

extern "C" bool fn_020c3328(void* p) { return true; }

extern "C" void* fn_020c3334(void*, void*) { return 0; }

extern "C" int fn_020c333c(const void*) { return 0; }

extern "C" bool fn_020c3344(void* p) { return true; }

extern "C" void* fn_020c334c(const void*) { return 0; }

extern "C" bool fn_020c3354(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020c3368(void*) {}

extern "C" void* fn_020c336c(const void*, unsigned int) { return 0; }

extern "C" bool fn_020c3504(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104873dc, data_104873e0, data_100171d4, Token,
                            data_10485ed4, data_10486d3c, data_100171c4, Token, data_10485ed0,
                            data_10486d38, data_100171b4);

extern "C" bool fn_020c350c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
