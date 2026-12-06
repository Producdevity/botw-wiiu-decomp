#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0240e9c8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0240ea1c(void* p) { return true; }

extern "C" unsigned char data_100acd78[];

extern "C" unsigned char data_100acd94[];

extern "C" unsigned char data_100acda0[];

extern "C" unsigned char data_100acdb0[];

extern "C" unsigned char data_100acdc0[];

extern "C" unsigned char data_100acdd0[];

extern "C" unsigned char data_100acd84[];

extern "C" unsigned char data_100acd80[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

struct PlayerSlide {
    unsigned char unknown_0[16];
    void* params[8];
};

extern "C" void fn_0240ed58(void* object) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_100acd78;
    if (true) {
        fn_030e9be0(object, &static_cast<PlayerSlide*>(object)->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100acd94;
    }
    if (true) {
        fn_030e9be0(object, &static_cast<PlayerSlide*>(object)->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100acda0;
    }
    if (true) {
        fn_030e9be0(object, &static_cast<PlayerSlide*>(object)->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100acdb0;
    }
    if (true) {
        fn_030e9be0(object, &static_cast<PlayerSlide*>(object)->params[3], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100acdc0;
    }
    if (true) {
        fn_030e9be0(object, &static_cast<PlayerSlide*>(object)->params[4], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100acdd0;
    }
    if (true) {
        fn_030e9be0(object, &static_cast<PlayerSlide*>(object)->params[5], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100acd84;
    }
    if (true) {
        fn_030e9d18(object, &static_cast<PlayerSlide*>(object)->params[6], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100acd80;
    }
    fn_030e9aa8(object, &static_cast<PlayerSlide*>(object)->params[7], &key);
}

extern "C" bool fn_0240f110(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0240f11c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0240f128(void* p) { return false; }

extern "C" bool fn_0240f130(void* p) { return false; }

extern "C" bool fn_0240f138(void* p) { return true; }

extern "C" bool fn_0240f140(void* p) { return false; }

extern "C" bool fn_0240f148(void* p) { return false; }

extern "C" bool fn_0240f150(void* p) { return true; }

extern "C" void* fn_0240f15c(void*, void*) { return 0; }

extern "C" int fn_0240f164(const void*) { return 0; }

extern "C" bool fn_0240f16c(void* p) { return true; }

extern "C" void* fn_0240f174(const void*) { return 0; }

extern "C" bool fn_0240f17c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0240f190(void*) {}

extern "C" void* fn_0240f194(const void*, unsigned int) { return 0; }

extern "C" bool fn_0240f19c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048aa84, data_1048aa88, data_100acd5c, Token,
                            data_10485ed4, data_10486d3c, data_100acd4c, Token, data_10485ed0,
                            data_10486d38, data_100acd3c);

extern "C" bool fn_0240f1a4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
