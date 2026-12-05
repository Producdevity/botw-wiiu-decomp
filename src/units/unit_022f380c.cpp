#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022f2ee0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_022f2f34(void* p) { return true; }

extern "C" unsigned char data_1007bb7c[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_022f3690(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1007bb7c;
    }
    fn_030e9be0(self, (char*)self + 20, &key);
}

extern "C" bool fn_022f3a54(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022f3a60(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022f3a6c(void* p) { return false; }

extern "C" bool fn_022f3a74(void* p) { return false; }

extern "C" bool fn_022f3a7c(void* p) { return true; }

extern "C" bool fn_022f3a84(void* p) { return false; }

extern "C" bool fn_022f3a8c(void* p) { return false; }

extern "C" bool fn_022f3a94(void* p) { return true; }

extern "C" void* fn_022f3aa0(void*, void*) { return 0; }

extern "C" int fn_022f3aa8(const void*) { return 0; }

extern "C" bool fn_022f3ab0(void* p) { return true; }

extern "C" void* fn_022f3ab8(const void*) { return 0; }

extern "C" bool fn_022f3ac0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022f3ad4(void*) {}

extern "C" void* fn_022f3ad8(const void*, unsigned int) { return 0; }

extern "C" bool fn_022f3ae0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489a3c, data_10489a38, data_1007bb3c, Token,
                            data_10485ed4, data_10486d3c, data_1007bb2c, Token, data_10485ed0,
                            data_10486d38, data_1007bb1c);

extern "C" bool fn_022f3ae8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
