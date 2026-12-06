#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02182ee8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02182f3c(void* p) { return true; }

extern "C" unsigned char data_10038878[];

extern "C" unsigned char data_10038884[];

extern "C" unsigned char data_10038890[];

extern "C" unsigned char data_10038870[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

struct Fn0218307cSelf {
    unsigned char unknown_0[16];
    void* params[4];
};

extern "C" void fn_0218307c(Fn0218307cSelf* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_10038878;
    if (true) {
        fn_030e9b44(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10038884;
    }
    if (true) {
        fn_030e9b44(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10038890;
    }
    if (true) {
        fn_030e9d18(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10038870;
    }
    fn_030e9aa8(self, &self->params[3], &key);
}

extern "C" unsigned data_104a5d9c;

extern "C" float data_104a5da0;

extern "C" float data_104a5da4;

extern "C" unsigned data_104a5da8;

extern "C" const float data_100388a0;

extern "C" const float data_100388a4;

extern "C" void fn_02183130() {
    data_104a5d9c = 0;
    data_104a5da0 = data_100388a0;
    data_104a5da4 = data_100388a4;
    data_104a5da8 = 0x8004efu;
}

extern "C" bool fn_02183170(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0218317c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02183188(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02183194(void* p) { return false; }

extern "C" bool fn_0218319c(void* p) { return false; }

extern "C" bool fn_021831a4(void* p) { return true; }

extern "C" bool fn_021831ac(void* p) { return false; }

extern "C" bool fn_021831b4(void* p) { return false; }

extern "C" bool fn_021831bc(void* p) { return true; }

extern "C" void* fn_021831c8(void*, void*) { return 0; }

extern "C" int fn_021831d0(const void*) { return 0; }

extern "C" bool fn_021831d8(void* p) { return true; }

extern "C" void* fn_021831e0(const void*) { return 0; }

extern "C" bool fn_021831e8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021831fc(void*) {}

extern "C" void* fn_02183200(const void*, unsigned int) { return 0; }

extern "C" bool fn_02183208(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488150, data_10488154, data_1003885c, Token,
                            data_10485ed4, data_10486d3c, data_1003884c, Token, data_10485ed0,
                            data_10486d38, data_1003883c);

extern "C" bool fn_02183210(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
