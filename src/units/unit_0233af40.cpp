#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0233ab60(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char data_10088454[];

extern "C" unsigned char data_1008844c[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_0233aecc(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10088454;
        fn_030e9d18(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1008844c;
    }
    fn_030e9aa8(self, (char*)self + 20, &key);
}

extern "C" bool fn_0233af94(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0233afa0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0233afac(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0233afb8(void* p) { return false; }

extern "C" bool fn_0233afc0(void* p) { return false; }

extern "C" bool fn_0233afc8(void* p) { return true; }

extern "C" bool fn_0233afd0(void* p) { return false; }

extern "C" bool fn_0233afd8(void* p) { return false; }

extern "C" bool fn_0233afe0(void* p) { return true; }

extern "C" void* fn_0233afec(void*, void*) { return 0; }

extern "C" int fn_0233aff4(const void*) { return 0; }

extern "C" bool fn_0233affc(void* p) { return true; }

extern "C" void* fn_0233b004(const void*) { return 0; }

extern "C" bool fn_0233b00c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0233b020(void*) {}

extern "C" void* fn_0233b024(const void*, unsigned int) { return 0; }

extern "C" bool fn_0233b02c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489ecc, data_10489ed0, data_10088434, Token,
                            data_10485ed4, data_10486d3c, data_100883f4, Token, data_10485ed0,
                            data_10486d38, data_100883e4);

extern "C" bool fn_0233b034(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
