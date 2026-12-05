#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020dc09c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_020dc0f0(void* p) { return true; }

extern "C" bool fn_020dc6b8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020dc6c4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020dc6d0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020dc6dc(void* p) { return false; }

extern "C" bool fn_020dc6e4(void* p) { return false; }

extern "C" bool fn_020dc6ec(void* p) { return true; }

extern "C" bool fn_020dc6f4(void* p) { return false; }

extern "C" bool fn_020dc6fc(void* p) { return false; }

extern "C" bool fn_020dc704(void* p) { return true; }

extern "C" void* fn_020dc710(void*, void*) { return 0; }

extern "C" int fn_020dc718(const void*) { return 0; }

extern "C" bool fn_020dc720(void* p) { return true; }

extern "C" void* fn_020dc728(const void*) { return 0; }

extern "C" bool fn_020dc730(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020dc744(void*) {}

extern "C" void* fn_020dc748(const void*, unsigned int) { return 0; }

extern "C" bool fn_020dc750(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048760c, data_10487610, data_1001b4e0, Token,
                            data_10485ed4, data_10486d3c, data_1001b4d0, Token, data_10485ed0,
                            data_10486d38, data_1001b4c0);

extern "C" bool fn_020dc758(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
