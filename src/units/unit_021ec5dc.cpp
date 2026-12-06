#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021ec2bc(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021ec310(void* p) { return true; }

extern "C" void fn_021ec318(void* p) { *(int*)((char*)p + 32) = 0; }

extern "C" unsigned char data_1004d354[];

extern "C" unsigned char data_1004d360[];

extern "C" unsigned char data_1004d34c[];

extern "C" unsigned char data_1004d36c[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

struct Fn021ec528Self {
    unsigned char unknown_0[16];
    void* params[4];
};

extern "C" void fn_021ec528(Fn021ec528Self* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_1004d354;
    if (true) {
        fn_030e9b44(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004d360;
    }
    if (true) {
        fn_030e9b44(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004d34c;
    }
    if (true) {
        fn_030e9b44(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004d36c;
    }
    fn_030e9b44(self, &self->params[3], &key);
}

extern "C" bool fn_021ec630(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021ec63c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021ec648(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021ec654(void* p) { return false; }

extern "C" bool fn_021ec65c(void* p) { return false; }

extern "C" bool fn_021ec664(void* p) { return true; }

extern "C" bool fn_021ec66c(void* p) { return false; }

extern "C" bool fn_021ec674(void* p) { return false; }

extern "C" bool fn_021ec67c(void* p) { return true; }

extern "C" void* fn_021ec688(void*, void*) { return 0; }

extern "C" int fn_021ec690(const void*) { return 0; }

extern "C" bool fn_021ec698(void* p) { return true; }

extern "C" void* fn_021ec6a0(const void*) { return 0; }

extern "C" bool fn_021ec6a8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021ec6bc(void*) {}

extern "C" void* fn_021ec6c0(const void*, unsigned int) { return 0; }

extern "C" bool fn_021ec6c8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104888ac, data_104888b0, data_1004d334, Token,
                            data_10485ed4, data_10486d3c, data_1004d324, Token, data_10485ed0,
                            data_10486d38, data_1004d314);

extern "C" bool fn_021ec6d0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
