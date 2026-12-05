#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02458d54(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02458eb0(void* p) { return true; }

extern "C" unsigned data_104c883c;

extern "C" float data_104c8840;

extern "C" float data_104c8844;

extern "C" unsigned data_104c8848;

extern "C" const float data_100ba4a0;

extern "C" const float data_100ba4a4;

extern "C" void fn_0245911c() {
    data_104c883c = 0;
    data_104c8840 = data_100ba4a0;
    data_104c8844 = data_100ba4a4;
    data_104c8848 = 0x8004efu;
}

extern "C" bool fn_0245915c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_024591a0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024591ac(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024591b8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_024591c4(void* p) { return false; }

extern "C" bool fn_024591cc(void* p) { return false; }

extern "C" bool fn_024591dc(void* p) { return false; }

extern "C" bool fn_024591e4(void* p) { return false; }

extern "C" bool fn_024591ec(void* p) { return true; }

extern "C" void* fn_024591f8(void*, void*) { return 0; }

extern "C" int fn_02459200(const void*) { return 0; }

extern "C" bool fn_02459208(void* p) { return true; }

extern "C" void* fn_02459210(const void*) { return 0; }

extern "C" bool fn_02459218(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0245922c(void*) {}

extern "C" void* fn_02459230(const void*, unsigned int) { return 0; }

extern "C" bool fn_024593cc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048af0c, data_1048af10, data_100ba474, Token,
                            data_10485ed4, data_10486d3c, data_100ba464, Token, data_10485ed0,
                            data_10486d38, data_100ba454);

extern "C" bool fn_024593d4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
