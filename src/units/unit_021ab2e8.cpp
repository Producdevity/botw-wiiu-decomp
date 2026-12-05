#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021aabd8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_021aac2c(void* p) { return true; }

extern "C" void fn_021aad10(int a0) {}

extern "C" unsigned data_104a8988;

extern "C" float data_104a898c;

extern "C" float data_104a8990;

extern "C" unsigned data_104a8994;

extern "C" const float data_1003f1ec;

extern "C" const float data_1003f1f0;

extern "C" void fn_021ab2e8() {
    data_104a8988 = 0;
    data_104a898c = data_1003f1ec;
    data_104a8990 = data_1003f1f0;
    data_104a8994 = 0x8004efu;
}

extern "C" bool fn_021ab328(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_021ab36c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_021ab3b0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021ab3bc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021ab3c8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021ab3d4(void* p) { return false; }

extern "C" bool fn_021ab3dc(void* p) { return false; }

extern "C" bool fn_021ab3e4(void* p) { return true; }

extern "C" bool fn_021ab3ec(void* p) { return false; }

extern "C" bool fn_021ab3f4(void* p) { return false; }

extern "C" bool fn_021ab3fc(void* p) { return true; }

extern "C" void* fn_021ab408(void*, void*) { return 0; }

extern "C" int fn_021ab410(const void*) { return 0; }

extern "C" bool fn_021ab418(void* p) { return true; }

extern "C" void* fn_021ab420(const void*) { return 0; }

extern "C" bool fn_021ab428(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021ab43c(void*) {}

extern "C" void* fn_021ab440(const void*, unsigned int) { return 0; }

extern "C" bool fn_021ab918(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104883ac, data_104883b0, data_1003f198, Token,
                            data_10485ed4, data_10486d3c, data_1003f188, Token, data_10485ed0,
                            data_10486d38, data_1003f178);

extern "C" bool fn_021ab920(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
