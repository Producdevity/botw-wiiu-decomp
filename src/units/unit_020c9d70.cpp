#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02357290(void* object, unsigned flags);

extern "C" void fn_020c9230(void* object, unsigned flags) {
    teardown::destroy<fn_02357290, 0, 0>(object, flags);
}

extern "C" unsigned data_1049da50;

extern "C" float data_1049da54;

extern "C" float data_1049da58;

extern "C" unsigned data_1049da5c;

extern "C" const float data_1001863c;

extern "C" const float data_10018640;

extern "C" void fn_020c9d70() {
    data_1049da50 = 0;
    data_1049da54 = data_1001863c;
    data_1049da58 = data_10018640;
    data_1049da5c = 0x8004efu;
}

extern "C" bool fn_020c9db0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_020c9df4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020c9e00(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020c9e0c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020c9e18(void* p) { return false; }

extern "C" bool fn_020c9e20(void* p) { return false; }

extern "C" bool fn_020c9e28(void* p) { return true; }

extern "C" bool fn_020c9e30(void* p) { return false; }

extern "C" bool fn_020c9e38(void* p) { return false; }

extern "C" bool fn_020c9e40(void* p) { return true; }

extern "C" void* fn_020c9e4c(void*, void*) { return 0; }

extern "C" int fn_020c9e54(const void*) { return 0; }

extern "C" bool fn_020c9e5c(void* p) { return true; }

extern "C" void* fn_020c9e64(const void*) { return 0; }

extern "C" bool fn_020c9e6c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020c9e80(void*) {}

extern "C" void* fn_020c9e84(const void*, unsigned int) { return 0; }

extern "C" bool fn_020ca01c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104874ec, data_104874e8, data_100185d4, Pointer,
                            data_10487364, data_10487368, data_100185c4, Pointer, data_1048735c,
                            data_10487360, data_100185b4, Token, data_10485ed4, data_10486d3c,
                            data_100185a4, Token, data_10485ed0, data_10486d38, data_10018594);

extern "C" bool fn_020ca024(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
