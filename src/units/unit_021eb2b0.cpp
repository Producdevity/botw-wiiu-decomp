#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

typedef void (*Action)(void*);

extern "C" unsigned fn_021ead14(void* p) {
    char* object = (char*)p + 40;
    void* const* vtable = *(void* const* const*)((char*)p + 44);
    ((Action)vtable[7])(object);
    return *(unsigned*)object;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021eadec(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021eae40(void* p) { return true; }

extern "C" unsigned char data_1004cf64[];

extern "C" unsigned char data_1004cf70[];

extern "C" unsigned char data_1004cf5c[];

extern "C" unsigned char data_1004cf84[];

extern "C" unsigned char data_1004cf90[];

extern "C" unsigned char data_1004cfa4[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

struct Fn021eb0e8Self {
    unsigned char unknown_0[16];
    void* params[6];
};

extern "C" void fn_021eb0e8(void* object) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_1004cf64;
    if (true) {
        fn_030e9b44(object, &static_cast<Fn021eb0e8Self*>(object)->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004cf70;
    }
    if (true) {
        fn_030e9b44(object, &static_cast<Fn021eb0e8Self*>(object)->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004cf5c;
    }
    if (true) {
        fn_030e9b44(object, &static_cast<Fn021eb0e8Self*>(object)->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004cf84;
    }
    if (true) {
        fn_030e9b44(object, &static_cast<Fn021eb0e8Self*>(object)->params[3], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004cf90;
    }
    if (true) {
        fn_030e9be0(object, &static_cast<Fn021eb0e8Self*>(object)->params[4], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004cfa4;
    }
    fn_030e9d18(object, &static_cast<Fn021eb0e8Self*>(object)->params[5], &key);
}

extern "C" bool fn_021eb304(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021eb310(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021eb31c(void* p) { return false; }

extern "C" bool fn_021eb324(void* p) { return false; }

extern "C" bool fn_021eb32c(void* p) { return true; }

extern "C" bool fn_021eb334(void* p) { return false; }

extern "C" bool fn_021eb33c(void* p) { return false; }

extern "C" bool fn_021eb344(void* p) { return true; }

extern "C" void* fn_021eb350(void*, void*) { return 0; }

extern "C" int fn_021eb358(const void*) { return 0; }

extern "C" bool fn_021eb360(void* p) { return true; }

extern "C" void* fn_021eb368(const void*) { return 0; }

extern "C" bool fn_021eb370(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021eb384(void*) {}

extern "C" void* fn_021eb388(const void*, unsigned int) { return 0; }

extern "C" bool fn_021eb390(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048888c, data_10488890, data_1004cf40, Token,
                            data_10485ed4, data_10486d3c, data_1004cf30, Token, data_10485ed0,
                            data_10486d38, data_1004cf20);

extern "C" bool fn_021eb398(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
