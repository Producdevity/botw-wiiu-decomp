#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02407aa8(void* p) { return true; }

extern "C" void fn_02408408(int a0) {}

namespace {
struct FloatPointerSource {
    char unknown_0[0x24];
    float* value;
};
} // namespace

extern "C" void fn_02b6001c(void*, void*, void*, void*, void*, float);

extern "C" void fn_02b604c4(void*, void*);

extern "C" int data_10549de8;

extern "C" void fn_02408560(void* object, void* target) {
    fn_02b6001c(target, 0, 0, 0, 0, *static_cast<FloatPointerSource*>(object)->value);
    fn_02b604c4(target, &data_10549de8);
}

extern "C" bool fn_02408ae4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02408af0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02408afc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02408b08(void* p) { return false; }

extern "C" bool fn_02408b10(void* p) { return false; }

extern "C" bool fn_02408b18(void* p) { return true; }

extern "C" bool fn_02408b20(void* p) { return false; }

extern "C" bool fn_02408b28(void* p) { return false; }

extern "C" bool fn_02408b30(void* p) { return true; }

extern "C" void* fn_02408b3c(void*, void*) { return 0; }

extern "C" int fn_02408b44(const void*) { return 0; }

extern "C" bool fn_02408b4c(void* p) { return true; }

extern "C" void* fn_02408b54(const void*) { return 0; }

extern "C" bool fn_02408b5c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02408b70(void*) {}

extern "C" void* fn_02408b74(const void*, unsigned int) { return 0; }

extern "C" bool fn_02408b7c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048aa24, data_1048aa20, data_100abaa0, Token,
                            data_10485ed4, data_10486d3c, data_100aba90, Token, data_10485ed0,
                            data_10486d38, data_100aba80);

extern "C" bool fn_02408b84(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
