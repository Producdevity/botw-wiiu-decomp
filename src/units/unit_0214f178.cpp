#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0214ed18(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0214ed6c(void* p) { return true; }

extern "C" unsigned char data_1002e57c[];

extern "C" unsigned char data_1002e588[];

extern "C" unsigned char data_1002e594[];

extern "C" unsigned char data_1002e574[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

struct Fn0214f0c4Self {
    unsigned char unknown_0[16];
    void* params[4];
};

extern "C" void fn_0214f0c4(Fn0214f0c4Self* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_1002e57c;
    if (true) {
        fn_030e9be0(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1002e588;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1002e594;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1002e574;
    }
    fn_030e9aa8(self, &self->params[3], &key);
}

extern "C" bool fn_0214f1cc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0214f1d8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0214f1e4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0214f1f0(void* p) { return false; }

extern "C" bool fn_0214f1f8(void* p) { return false; }

extern "C" bool fn_0214f200(void* p) { return true; }

extern "C" bool fn_0214f208(void* p) { return false; }

extern "C" bool fn_0214f210(void* p) { return false; }

extern "C" bool fn_0214f218(void* p) { return true; }

extern "C" void* fn_0214f224(void*, void*) { return 0; }

extern "C" int fn_0214f22c(const void*) { return 0; }

extern "C" bool fn_0214f234(void* p) { return true; }

extern "C" void* fn_0214f23c(const void*) { return 0; }

extern "C" bool fn_0214f244(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0214f258(void*) {}

extern "C" void* fn_0214f25c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0214f264(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487d7c, data_10487d78, data_1002e528, Token,
                            data_10485ed4, data_10486d3c, data_1002e518, Token, data_10485ed0,
                            data_10486d38, data_1002e508);

extern "C" bool fn_0214f26c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
