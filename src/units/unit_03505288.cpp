#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_03504bcc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_03504fdc(void* p) { return true; }

extern "C" unsigned data_105559b8;

extern "C" float data_105559bc;

extern "C" float data_105559c0;

extern "C" unsigned data_105559c4;

extern "C" const float data_102d257c;

extern "C" const float data_102d2580;

extern "C" void fn_03505288() {
    data_105559b8 = 0;
    data_105559bc = data_102d257c;
    data_105559c0 = data_102d2580;
    data_105559c4 = 0x8004efu;
}

extern "C" bool fn_035052c8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_035052d4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_035052e0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_035052ec(void* p) { return false; }

extern "C" bool fn_035052f4(void* p) { return false; }

extern "C" bool fn_03505304(void* p) { return false; }

extern "C" bool fn_0350530c(void* p) { return false; }

extern "C" bool fn_03505314(void* p) { return true; }

extern "C" void* fn_03505320(void*, void*) { return 0; }

extern "C" int fn_03505328(const void*) { return 0; }

extern "C" bool fn_03505330(void* p) { return true; }

extern "C" void* fn_03505338(const void*) { return 0; }

extern "C" bool fn_03505340(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_03505354(void*) {}

extern "C" void* fn_03505358(const void*, unsigned int) { return 0; }

extern "C" bool fn_03505514(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fef4, data_10494064, data_102d251c, Token,
                            data_10485ed4, data_10486d3c, data_102d250c, Token, data_10485ed0,
                            data_10486d38, data_102d24fc);

extern "C" bool fn_0350551c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
