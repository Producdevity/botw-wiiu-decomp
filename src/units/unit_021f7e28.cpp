#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021f7568(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_021f75bc(void* p) { return true; }

extern "C" unsigned char data_1004f67c[];

extern "C" unsigned char data_1004f684[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_030ea23c(void*, void*, void*);

extern "C" void fn_021f7db4(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004f67c;
        fn_030e9aa8(self, (char*)self + 20, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004f684;
    }
    fn_030ea23c(self, (char*)self + 28, &key);
}

extern "C" bool fn_021f7e9c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021f7ea8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021f7eb4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021f7ec0(void* p) { return false; }

extern "C" bool fn_021f7ec8(void* p) { return false; }

extern "C" bool fn_021f7ed0(void* p) { return true; }

extern "C" bool fn_021f7ed8(void* p) { return false; }

extern "C" bool fn_021f7ee0(void* p) { return false; }

extern "C" bool fn_021f7ee8(void* p) { return true; }

extern "C" void* fn_021f7ef4(void*, void*) { return 0; }

extern "C" int fn_021f7efc(const void*) { return 0; }

extern "C" bool fn_021f7f04(void* p) { return true; }

extern "C" void* fn_021f7f0c(const void*) { return 0; }

extern "C" bool fn_021f7f14(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021f7f28(void*) {}

extern "C" void* fn_021f7f2c(const void*, unsigned int) { return 0; }

extern "C" bool fn_021f7f34(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104889a8, data_104889ac, data_1004f644, Token,
                            data_10485ed4, data_10486d3c, data_1004f634, Token, data_10485ed0,
                            data_10486d38, data_1004f624);

extern "C" bool fn_021f7f3c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
