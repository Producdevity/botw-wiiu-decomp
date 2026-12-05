#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023d90c0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_023d9114(void* p) { return true; }

extern "C" unsigned char data_100a4310[];

extern "C" unsigned char data_100a4308[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_023d9790(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100a4310;
        fn_030e9d18(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100a4308;
    }
    fn_030e9aa8(self, (char*)self + 20, &key);
}

extern "C" bool fn_023d9a2c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023d9a38(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023d9a44(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023d9a50(void* p) { return false; }

extern "C" bool fn_023d9a58(void* p) { return false; }

extern "C" bool fn_023d9a60(void* p) { return true; }

extern "C" bool fn_023d9a68(void* p) { return false; }

extern "C" bool fn_023d9a70(void* p) { return false; }

extern "C" bool fn_023d9a78(void* p) { return true; }

extern "C" void* fn_023d9a84(void*, void*) { return 0; }

extern "C" int fn_023d9a8c(const void*) { return 0; }

extern "C" bool fn_023d9a94(void* p) { return true; }

extern "C" void* fn_023d9a9c(const void*) { return 0; }

extern "C" bool fn_023d9aa4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023d9ab8(void*) {}

extern "C" void* fn_023d9abc(const void*, unsigned int) { return 0; }

extern "C" bool fn_023d9ac4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a7ac, data_1048a7a8, data_100a427c, Token,
                            data_10485ed4, data_10486d3c, data_100a426c, Token, data_10485ed0,
                            data_10486d38, data_100a425c);

extern "C" bool fn_023d9acc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
