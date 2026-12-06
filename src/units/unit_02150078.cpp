#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0214fc1c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0214fc70(void* p) { return true; }

extern "C" unsigned char data_1002e90c[];

extern "C" unsigned char data_1002e918[];

extern "C" unsigned char data_1002e928[];

extern "C" unsigned char data_1002e904[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

struct Fn0214ffc4Self {
    unsigned char unknown_0[16];
    void* params[4];
};

extern "C" void fn_0214ffc4(Fn0214ffc4Self* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_1002e90c;
    if (true) {
        fn_030e9be0(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1002e918;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1002e928;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1002e904;
    }
    fn_030e9aa8(self, &self->params[3], &key);
}

extern "C" bool fn_021502a0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021502ac(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021502b8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021502c4(void* p) { return false; }

extern "C" bool fn_021502cc(void* p) { return false; }

extern "C" bool fn_021502d4(void* p) { return true; }

extern "C" bool fn_021502dc(void* p) { return false; }

extern "C" bool fn_021502e4(void* p) { return false; }

extern "C" bool fn_021502ec(void* p) { return true; }

extern "C" void* fn_021502f8(void*, void*) { return 0; }

extern "C" int fn_02150300(const void*) { return 0; }

extern "C" bool fn_02150308(void* p) { return true; }

extern "C" void* fn_02150310(const void*) { return 0; }

extern "C" bool fn_02150318(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0215032c(void*) {}

extern "C" void* fn_02150330(const void*, unsigned int) { return 0; }

extern "C" bool fn_02150338(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487d8c, data_10487d88, data_1002e8a0, Token,
                            data_10485ed4, data_10486d3c, data_1002e890, Token, data_10485ed0,
                            data_10486d38, data_1002e880);

extern "C" bool fn_02150340(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
