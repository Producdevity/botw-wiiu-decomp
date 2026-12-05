#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_1057f3c4[];

extern "C" void* fn_022839fc() { return data_1057f3c4; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02283af0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02283b44(void* p) { return true; }

extern "C" unsigned data_104b28bc;

extern "C" float data_104b28c0;

extern "C" float data_104b28c4;

extern "C" unsigned data_104b28c8;

extern "C" const float data_1006c670;

extern "C" const float data_1006c674;

extern "C" void fn_022842e8() {
    data_104b28bc = 0;
    data_104b28c0 = data_1006c670;
    data_104b28c4 = data_1006c674;
    data_104b28c8 = 0x8004efu;
}

extern "C" bool fn_02284328(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_0228436c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02284378(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02284384(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02284390(void* p) { return false; }

extern "C" bool fn_02284398(void* p) { return false; }

extern "C" bool fn_022843a0(void* p) { return true; }

extern "C" bool fn_022843a8(void* p) { return false; }

extern "C" bool fn_022843b0(void* p) { return false; }

extern "C" bool fn_022843b8(void* p) { return true; }

extern "C" void* fn_022843c4(void*, void*) { return 0; }

extern "C" int fn_022843cc(const void*) { return 0; }

extern "C" bool fn_022843d4(void* p) { return true; }

extern "C" void* fn_022843dc(const void*) { return 0; }

extern "C" bool fn_022843e4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022843f8(void*) {}

extern "C" void* fn_022843fc(const void*, unsigned int) { return 0; }

extern "C" bool fn_02284594(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10487488, data_1048748c, data_1006c5a8, Pointer,
                            data_10487388, data_10487384, data_1006c598, Pointer, data_10487130,
                            data_10487158, data_1006c588, Token, data_10485ed4, data_10486d3c,
                            data_1006c578, Token, data_10485ed0, data_10486d38, data_1006c568);

extern "C" bool fn_0228459c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
