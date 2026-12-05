#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0215d034(void* p) { return false; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0215d118(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0215d16c(void* p) { return true; }

extern "C" unsigned data_104a3118;

extern "C" float data_104a311c;

extern "C" float data_104a3120;

extern "C" unsigned data_104a3124;

extern "C" const float data_10031378;

extern "C" const float data_1003137c;

extern "C" void fn_0215d8a4() {
    data_104a3118 = 0;
    data_104a311c = data_10031378;
    data_104a3120 = data_1003137c;
    data_104a3124 = 0x8004efu;
}

extern "C" bool fn_0215d8e4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0215d928(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_0215d96c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0215d978(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0215d984(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0215d990(void* p) { return false; }

extern "C" bool fn_0215d998(void* p) { return false; }

extern "C" bool fn_0215d9a0(void* p) { return true; }

extern "C" bool fn_0215d9a8(void* p) { return false; }

extern "C" bool fn_0215d9b0(void* p) { return false; }

extern "C" bool fn_0215d9b8(void* p) { return true; }

extern "C" void* fn_0215d9c4(void*, void*) { return 0; }

extern "C" int fn_0215d9cc(const void*) { return 0; }

extern "C" bool fn_0215d9d4(void* p) { return true; }

extern "C" void* fn_0215d9dc(const void*) { return 0; }

extern "C" bool fn_0215d9e4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0215d9f8(void*) {}

extern "C" void* fn_0215d9fc(const void*, unsigned int) { return 0; }

extern "C" bool fn_0215ded4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487ea4, data_10487ea0, data_10031314, Token,
                            data_10485ed4, data_10486d3c, data_10031304, Token, data_10485ed0,
                            data_10486d38, data_100312f4);

extern "C" bool fn_0215dedc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
