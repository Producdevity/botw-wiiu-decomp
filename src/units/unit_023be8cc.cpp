#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023be594(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023be5e8(void* p) { return true; }

extern "C" unsigned char data_100a0514[];

extern "C" unsigned char data_100a0524[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_023be858(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100a0514;
        fn_030e9be0(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100a0524;
    }
    fn_030e9d18(self, (char*)self + 20, &key);
}

extern "C" bool fn_023be920(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023be92c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023be938(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023be944(void* p) { return false; }

extern "C" bool fn_023be94c(void* p) { return false; }

extern "C" bool fn_023be954(void* p) { return true; }

extern "C" bool fn_023be95c(void* p) { return false; }

extern "C" bool fn_023be964(void* p) { return false; }

extern "C" bool fn_023be96c(void* p) { return true; }

extern "C" void* fn_023be978(void*, void*) { return 0; }

extern "C" int fn_023be980(const void*) { return 0; }

extern "C" bool fn_023be988(void* p) { return true; }

extern "C" void* fn_023be990(const void*) { return 0; }

extern "C" bool fn_023be998(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023be9ac(void*) {}

extern "C" void* fn_023be9b0(const void*, unsigned int) { return 0; }

extern "C" bool fn_023be9b8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a6c0, data_1048a6bc, data_100a04dc, Token,
                            data_10485ed4, data_10486d3c, data_100a04cc, Token, data_10485ed0,
                            data_10486d38, data_100a04bc);

extern "C" bool fn_023be9c0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
