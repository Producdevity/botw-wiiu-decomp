#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021bb034(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021bb088(void* p) { return true; }

extern "C" unsigned data_104a9644;

extern "C" float data_104a9648;

extern "C" float data_104a964c;

extern "C" unsigned data_104a9650;

extern "C" const float data_10042060;

extern "C" const float data_10042064;

extern "C" void fn_021bb4e8() {
    data_104a9644 = 0;
    data_104a9648 = data_10042060;
    data_104a964c = data_10042064;
    data_104a9650 = 0x8004efu;
}

extern "C" bool fn_021bb528(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_021bb56c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021bb578(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021bb584(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021bb590(void* p) { return false; }

extern "C" bool fn_021bb598(void* p) { return false; }

extern "C" bool fn_021bb5a0(void* p) { return true; }

extern "C" bool fn_021bb5a8(void* p) { return false; }

extern "C" bool fn_021bb5b0(void* p) { return false; }

extern "C" bool fn_021bb5b8(void* p) { return true; }

extern "C" void* fn_021bb5c4(void*, void*) { return 0; }

extern "C" int fn_021bb5cc(const void*) { return 0; }

extern "C" bool fn_021bb5d4(void* p) { return true; }

extern "C" void* fn_021bb5dc(const void*) { return 0; }

extern "C" bool fn_021bb5e4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021bb5f8(void*) {}

extern "C" void* fn_021bb5fc(const void*, unsigned int) { return 0; }

extern "C" bool fn_021bb794(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104884e8, data_104884ec, data_10042034, Token,
                            data_10485ed4, data_10486d3c, data_10042024, Token, data_10485ed0,
                            data_10486d38, data_10042014);

extern "C" bool fn_021bb79c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
