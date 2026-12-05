#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0215e124(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" unsigned data_104a3128;

extern "C" float data_104a312c;

extern "C" float data_104a3130;

extern "C" unsigned data_104a3134;

extern "C" const float data_10031558;

extern "C" const float data_1003155c;

extern "C" void fn_0215ecf4() {
    data_104a3128 = 0;
    data_104a312c = data_10031558;
    data_104a3130 = data_1003155c;
    data_104a3134 = 0x8004efu;
}

extern "C" bool fn_0215ed34(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_0215ed78(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0215ed84(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0215ed90(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0215ed9c(void* p) { return false; }

extern "C" bool fn_0215eda4(void* p) { return false; }

extern "C" bool fn_0215edac(void* p) { return true; }

extern "C" bool fn_0215edb4(void* p) { return false; }

extern "C" bool fn_0215edbc(void* p) { return false; }

extern "C" bool fn_0215edc4(void* p) { return true; }

extern "C" void* fn_0215edd0(void*, void*) { return 0; }

extern "C" int fn_0215edd8(const void*) { return 0; }

extern "C" bool fn_0215ede0(void* p) { return true; }

extern "C" void* fn_0215ede8(const void*) { return 0; }

extern "C" bool fn_0215edf0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0215ee04(void*) {}

extern "C" void* fn_0215ee08(const void*, unsigned int) { return 0; }

extern "C" bool fn_0215efa0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487eac, data_10487ea8, data_100314ac, Token,
                            data_10485ed4, data_10486d3c, data_1003149c, Token, data_10485ed0,
                            data_10486d38, data_1003148c);

extern "C" bool fn_0215efa8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
