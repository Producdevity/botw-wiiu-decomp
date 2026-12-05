#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_10090ad0[];

extern "C" unsigned char data_10090ad8[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_02369c1c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10090ad0;
        fn_030e9b44(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10090ad8;
    }
    fn_030e9aa8(self, (char*)self + 20, &key);
}

extern "C" bool fn_02369d04(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02369d10(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02369d1c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02369d28(void* p) { return false; }

extern "C" bool fn_02369d30(void* p) { return false; }

extern "C" bool fn_02369d38(void* p) { return true; }

extern "C" bool fn_02369d40(void* p) { return true; }

extern "C" bool fn_02369d48(void* p) { return false; }

extern "C" bool fn_02369d50(void* p) { return false; }

extern "C" bool fn_02369d58(void* p) { return true; }

extern "C" void* fn_02369d64(void*, void*) { return 0; }

extern "C" int fn_02369d6c(const void*) { return 0; }

extern "C" bool fn_02369d74(void* p) { return true; }

extern "C" void* fn_02369d7c(const void*) { return 0; }

extern "C" bool fn_02369d84(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02369d98(void*) {}

extern "C" void* fn_02369d9c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02369da4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a190, data_1048a194, data_10090a90, Token,
                            data_10485ed4, data_10486d3c, data_10090a70, Token, data_10485ed0,
                            data_10486d38, data_10090a60);

extern "C" bool fn_02369dac(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
