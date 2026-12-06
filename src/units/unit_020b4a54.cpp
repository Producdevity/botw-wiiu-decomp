#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020b46f8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" unsigned char data_100150ac[];

extern "C" unsigned char data_100150b4[];

extern "C" unsigned char data_100150bc[];

extern "C" unsigned char data_100150cc[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_030ea03c(void*, void*, void*);

extern "C" void fn_030ea23c(void*, void*, void*);

struct Fn020b49a0Self {
    unsigned char unknown_0[16];
    void* params[4];
};

extern "C" void fn_020b49a0(Fn020b49a0Self* self) {
    SafeString key;
    SafeString* k = &key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_100150ac;
    if (true) {
        fn_030e9b44(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100150b4;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100150bc;
    }
    if (true) {
        fn_030ea03c(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100150cc;
    }
    fn_030ea23c(self, &self->params[3], k);
}

extern "C" unsigned data_1049d12c;

extern "C" float data_1049d130;

extern "C" float data_1049d134;

extern "C" unsigned data_1049d138;

extern "C" const float data_100150dc;

extern "C" const float data_100150e0;

extern "C" void fn_020b4a54() {
    data_1049d12c = 0;
    data_1049d130 = data_100150dc;
    data_1049d134 = data_100150e0;
    data_1049d138 = 0x8004efu;
}

extern "C" bool fn_020b4a94(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020b4aa0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020b4aac(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020b4ab8(void* p) { return false; }

extern "C" bool fn_020b4ac0(void* p) { return false; }

extern "C" bool fn_020b4ac8(void* p) { return true; }

extern "C" bool fn_020b4ad0(void* p) { return false; }

extern "C" bool fn_020b4ad8(void* p) { return false; }

extern "C" bool fn_020b4ae0(void* p) { return true; }

extern "C" void* fn_020b4aec(void*, void*) { return 0; }

extern "C" int fn_020b4af4(const void*) { return 0; }

extern "C" bool fn_020b4afc(void* p) { return true; }

extern "C" void* fn_020b4b04(const void*) { return 0; }

extern "C" bool fn_020b4b0c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020b4b20(void*) {}

extern "C" void* fn_020b4b24(const void*, unsigned int) { return 0; }

extern "C" bool fn_020b4b2c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487284, data_10487288, data_10015088, Token,
                            data_10485ed4, data_10486d3c, data_10015078, Token, data_10485ed0,
                            data_10486d38, data_10015068);

extern "C" bool fn_020b4b34(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
