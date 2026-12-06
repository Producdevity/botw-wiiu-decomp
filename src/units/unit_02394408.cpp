#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02393f10(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02393f64(void* p) { return true; }

extern "C" unsigned char data_1009793c[];

extern "C" unsigned char data_10097908[];

extern "C" unsigned char data_10097950[];

extern "C" unsigned char data_10097918[];

extern "C" unsigned char data_1009792c[];

extern "C" unsigned char data_1009795c[];

extern "C" unsigned char data_1009796c[];

extern "C" unsigned char data_10097900[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

struct SandwormDamageJumpReaction {
    unsigned char unknown_0[16];
    void* params[8];
};

extern "C" void fn_023942d4(SandwormDamageJumpReaction* self) {
    SafeString key;
    const SafeString* k = &key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_1009793c;
    if (true) {
        fn_030e9be0(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10097908;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10097950;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10097918;
    }
    if (true) {
        fn_030e9be0(self, &self->params[3], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1009792c;
    }
    if (true) {
        fn_030e9be0(self, &self->params[4], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1009795c;
    }
    if (true) {
        fn_030e9d18(self, &self->params[5], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1009796c;
    }
    if (true) {
        fn_030e9d18(self, &self->params[6], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10097900;
    }
    fn_030e9aa8(self, &self->params[7], k);
}

extern "C" bool fn_02394630(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0239463c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02394648(void* p) { return false; }

extern "C" bool fn_02394650(void* p) { return false; }

extern "C" bool fn_02394658(void* p) { return true; }

extern "C" bool fn_02394660(void* p) { return false; }

extern "C" bool fn_02394668(void* p) { return false; }

extern "C" bool fn_02394670(void* p) { return true; }

extern "C" void* fn_0239467c(void*, void*) { return 0; }

extern "C" int fn_02394684(const void*) { return 0; }

extern "C" bool fn_0239468c(void* p) { return true; }

extern "C" void* fn_02394694(const void*) { return 0; }

extern "C" bool fn_0239469c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023946b0(void*) {}

extern "C" void* fn_023946b4(const void*, unsigned int) { return 0; }

extern "C" bool fn_023946bc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a3c4, data_1048a3c8, data_10097894, Token,
                            data_10485ed4, data_10486d3c, data_10097884, Token, data_10485ed0,
                            data_10486d38, data_10097874);

extern "C" bool fn_023946c4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
