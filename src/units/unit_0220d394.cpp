#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0220d0bc(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0220d110(void* p) { return true; }

extern "C" void fn_0220d118(void* p) { *((unsigned char*)p + 24) = 0; }

extern "C" unsigned char data_100543bc[];

extern "C" unsigned char data_100543c4[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_0220d320(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100543bc;
        fn_030e9b44(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100543c4;
    }
    fn_030e9d18(self, (char*)self + 20, &key);
}

extern "C" bool fn_0220d3e8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0220d3f4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0220d400(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0220d40c(void* p) { return false; }

extern "C" bool fn_0220d414(void* p) { return false; }

extern "C" bool fn_0220d41c(void* p) { return true; }

extern "C" bool fn_0220d424(void* p) { return false; }

extern "C" bool fn_0220d42c(void* p) { return false; }

extern "C" bool fn_0220d434(void* p) { return true; }

extern "C" void* fn_0220d440(void*, void*) { return 0; }

extern "C" int fn_0220d448(const void*) { return 0; }

extern "C" bool fn_0220d450(void* p) { return true; }

extern "C" void* fn_0220d458(const void*) { return 0; }

extern "C" bool fn_0220d460(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0220d474(void*) {}

extern "C" void* fn_0220d478(const void*, unsigned int) { return 0; }

extern "C" bool fn_0220d480(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488b68, data_10488b6c, data_1005439c, Token,
                            data_10485ed4, data_10486d3c, data_1005438c, Token, data_10485ed0,
                            data_10486d38, data_1005437c);

extern "C" bool fn_0220d488(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
