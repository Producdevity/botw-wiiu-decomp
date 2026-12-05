#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

typedef int s32;

extern "C" void fn_02b27110(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

extern "C" void fn_02374478(void* object, s32 flags) {
    if (object != 0) {
        fn_02b27110((char*)object + 0x74, 2U);
        fn_030eb73c((char*)object + 4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_023744d8(void* p) { return true; }

extern "C" bool fn_023755d4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02375618(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02375624(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02375630(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0237563c(void* p) { return false; }

extern "C" bool fn_02375644(void* p) { return false; }

extern "C" bool fn_0237564c(void* p) { return true; }

extern "C" bool fn_02375654(void* p) { return false; }

extern "C" bool fn_0237565c(void* p) { return false; }

extern "C" bool fn_02375664(void* p) { return true; }

extern "C" void* fn_02375670(void*, void*) { return 0; }

extern "C" int fn_02375678(const void*) { return 0; }

extern "C" bool fn_02375680(void* p) { return true; }

extern "C" void* fn_02375688(const void*) { return 0; }

extern "C" bool fn_02375690(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023756a4(void*) {}

extern "C" void* fn_023756a8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02375840(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a220, data_1048a224, data_100927b4, Token,
                            data_10485ed4, data_10486d3c, data_100927a4, Token, data_10485ed0,
                            data_10486d38, data_10092794);

extern "C" bool fn_02375848(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
