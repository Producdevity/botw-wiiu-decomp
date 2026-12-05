#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_024178b0(void* object, unsigned flags);

extern "C" void fn_02418d6c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_024178b0, 0, 0>(object, release_flags);
}

extern "C" void fn_0339a0c4(void*);

extern "C" int fn_02419354(void** self, void** other) {
    int slot = 0x24;
    if (*(*(unsigned int* (**)(void**))((char*)*other + slot))(other) == 0x03000003U) {
        fn_0339a0c4(*self);
    }
    int result = 0;
    return result;
}

extern "C" unsigned data_104c5e88;

extern "C" float data_104c5e8c;

extern "C" float data_104c5e90;

extern "C" unsigned data_104c5e94;

extern "C" const float data_100aeac4;

extern "C" const float data_100aeac8;

extern "C" void fn_024193b0() {
    data_104c5e88 = 0;
    data_104c5e8c = data_100aeac4;
    data_104c5e90 = data_100aeac8;
    data_104c5e94 = 0x8004efu;
}

extern "C" bool fn_024193f0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024193fc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02419408(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02419414(void* p) { return false; }

extern "C" bool fn_0241941c(void* p) { return false; }

extern "C" bool fn_02419424(void* p) { return true; }

extern "C" bool fn_0241942c(void* p) { return false; }

extern "C" bool fn_02419434(void* p) { return true; }

extern "C" void* fn_02419440(void*, void*) { return 0; }

extern "C" int fn_02419448(const void*) { return 0; }

extern "C" bool fn_02419450(void* p) { return true; }

extern "C" void* fn_02419458(const void*) { return 0; }

extern "C" bool fn_02419460(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02419474(void*) {}

extern "C" void* fn_02419478(const void*, unsigned int) { return 0; }

extern "C" bool fn_02419480(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ab2c, data_1048ab30, data_100aea68, Token,
                            data_10485ed4, data_10486d3c, data_100aea58, Token, data_10485ed0,
                            data_10486d38, data_100aea48);

extern "C" bool fn_02419488(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
