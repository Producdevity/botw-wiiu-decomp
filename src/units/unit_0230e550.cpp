#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0230de7c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0230ded0(void* p) { return true; }

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" unsigned char data_10081db8[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0230e510(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10081db8;
    }
    fn_030ea284(self, (char*)self + 68, &key);
}

extern "C" unsigned data_104b6810;

extern "C" float data_104b6814;

extern "C" float data_104b6818;

extern "C" unsigned data_104b681c;

extern "C" const float data_10081dc8;

extern "C" const float data_10081dcc;

extern "C" void fn_0230e550() {
    data_104b6810 = 0;
    data_104b6814 = data_10081dc8;
    data_104b6818 = data_10081dcc;
    data_104b681c = 0x8004efu;
}

extern "C" bool fn_0230e590(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0230e59c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0230e5a8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0230e5b4(void* p) { return false; }

extern "C" bool fn_0230e5bc(void* p) { return false; }

extern "C" bool fn_0230e5c4(void* p) { return true; }

extern "C" bool fn_0230e5cc(void* p) { return false; }

extern "C" bool fn_0230e5d4(void* p) { return false; }

extern "C" bool fn_0230e5dc(void* p) { return true; }

extern "C" void* fn_0230e5e8(void*, void*) { return 0; }

extern "C" int fn_0230e5f0(const void*) { return 0; }

extern "C" bool fn_0230e5f8(void* p) { return true; }

extern "C" void* fn_0230e600(const void*) { return 0; }

extern "C" bool fn_0230e608(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0230e61c(void*) {}

extern "C" void* fn_0230e620(const void*, unsigned int) { return 0; }

extern "C" bool fn_0230e628(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489c90, data_10489c94, data_10081d44, Token,
                            data_10485ed4, data_10486d3c, data_10081d34, Token, data_10485ed0,
                            data_10486d38, data_10081d24);

extern "C" bool fn_0230e630(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
