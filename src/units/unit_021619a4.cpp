#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02161128(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0216117c(void* p) { return true; }

extern "C" unsigned char data_10032264[];

extern "C" unsigned char data_1003225c[];

extern "C" unsigned char data_10032270[];

extern "C" unsigned char data_10032254[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_030e9c7c(void*, void*, void*);

struct DirectToWindDirection {
    unsigned char unknown_0[16];
    void* params[4];
};

extern "C" void fn_021618f0(DirectToWindDirection* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_10032264;
    if (true) {
        fn_030e9be0(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1003225c;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10032270;
    }
    if (true) {
        fn_030e9c7c(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10032254;
    }
    fn_030e9c7c(self, &self->params[3], &key);
}

extern "C" bool fn_02161a04(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02161a10(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02161a1c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02161a28(void* p) { return false; }

extern "C" bool fn_02161a30(void* p) { return false; }

extern "C" bool fn_02161a38(void* p) { return true; }

extern "C" bool fn_02161a40(void* p) { return false; }

extern "C" bool fn_02161a48(void* p) { return false; }

extern "C" bool fn_02161a50(void* p) { return true; }

extern "C" void* fn_02161a5c(void*, void*) { return 0; }

extern "C" int fn_02161a64(const void*) { return 0; }

extern "C" bool fn_02161a6c(void* p) { return true; }

extern "C" void* fn_02161a74(const void*) { return 0; }

extern "C" bool fn_02161a7c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02161a90(void*) {}

extern "C" void* fn_02161a94(const void*, unsigned int) { return 0; }

extern "C" bool fn_02161a9c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487efc, data_10487ef8, data_10032218, Token,
                            data_10485ed4, data_10486d3c, data_10032208, Token, data_10485ed0,
                            data_10486d38, data_100321f8);

extern "C" bool fn_02161aa4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
