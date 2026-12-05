#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02224c90(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02224ce4(void*, void*) { return true; }

extern "C" unsigned char data_1005a7b0[];

extern "C" unsigned char data_1005a7c0[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_02224ff8(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1005a7b0;
        fn_030e9b44(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1005a7c0;
    }
    fn_030e9d18(self, (char*)self + 20, &key);
}

extern "C" bool fn_02225294(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022252a0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022252ac(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022252b8(void*) { return false; }

extern "C" bool fn_022252c0(void*) { return false; }

extern "C" bool fn_022252c8(void* p) { return true; }

extern "C" bool fn_022252d0(void* p) { return false; }

extern "C" bool fn_022252d8(void* p) { return false; }

extern "C" bool fn_022252e0(void*) { return true; }

extern "C" void fn_022252e8(void*) {}

extern "C" void* fn_022252ec(void*, void*) { return 0; }

extern "C" int fn_022252f4(const void*) { return 0; }

extern "C" bool fn_022252fc(void*, void*, void*) { return true; }

extern "C" void* fn_02225304(const void*) { return 0; }

extern "C" bool fn_0222530c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02225320(void*) {}

extern "C" void* fn_02225324(const void*, unsigned int) { return 0; }

extern "C" bool fn_0222532c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488e38, data_10488e3c, data_1005a748, Token,
                            data_10485ed4, data_10486d3c, data_1005a738, Token, data_10485ed0,
                            data_10486d38, data_1005a728);

extern "C" bool fn_02225334(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
