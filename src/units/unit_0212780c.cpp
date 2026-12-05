#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02127460(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021274b4(void* p) { return true; }

extern "C" unsigned char data_10027be0[];

extern "C" unsigned char data_10027bd8[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02127798(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10027be0;
        fn_030e9be0(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10027bd8;
    }
    fn_030e9be0(self, (char*)self + 20, &key);
}

extern "C" bool fn_02127860(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0212786c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02127878(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02127884(void* p) { return false; }

extern "C" bool fn_0212788c(void* p) { return false; }

extern "C" bool fn_02127894(void* p) { return true; }

extern "C" bool fn_0212789c(void* p) { return false; }

extern "C" bool fn_021278a4(void* p) { return false; }

extern "C" bool fn_021278ac(void* p) { return true; }

extern "C" void* fn_021278b8(void*, void*) { return 0; }

extern "C" int fn_021278c0(const void*) { return 0; }

extern "C" bool fn_021278c8(void* p) { return true; }

extern "C" void* fn_021278d0(const void*) { return 0; }

extern "C" bool fn_021278d8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021278ec(void*) {}

extern "C" void* fn_021278f0(const void*, unsigned int) { return 0; }

extern "C" bool fn_021278f8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487ac0, data_10487abc, data_10027ba8, Token,
                            data_10485ed4, data_10486d3c, data_10027b98, Token, data_10485ed0,
                            data_10486d38, data_10027b88);

extern "C" bool fn_02127900(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
