#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cdf640(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02cdf694(const unsigned char*) { return true; }

extern "C" unsigned char data_101d9dd4[];

extern "C" unsigned char data_101d9df0[];

extern "C" unsigned char data_101d9dfc[];

extern "C" unsigned char data_101d9de0[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

struct Fn02cdfc00Self {
    unsigned char unknown_0[20];
    void* params[4];
};

extern "C" void fn_02cdfc00(Fn02cdfc00Self* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_101d9dd4;
    if (true) {
        fn_030e9be0(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d9df0;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d9dfc;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d9de0;
    }
    fn_030e9be0(self, &self->params[3], &key);
}

extern "C" bool fn_02cdfedc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cdfee8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cdfef4(void* p) { return false; }

extern "C" bool fn_02cdfefc(void* p) { return false; }

extern "C" bool fn_02cdff04(void* p) { return true; }

extern "C" bool fn_02cdff0c(void* p) { return true; }

extern "C" bool fn_02cdff14(void* p) { return false; }

extern "C" bool fn_02cdff1c(void* p) { return false; }

extern "C" bool fn_02cdff24(void* p) { return true; }

extern "C" void* fn_02cdff30(void*, void*) { return 0; }

extern "C" int fn_02cdff38(const void*) { return 0; }

extern "C" bool fn_02cdff40(void* p) { return true; }

extern "C" void* fn_02cdff48(const void*) { return 0; }

extern "C" bool fn_02cdff50(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cdff64(void*) {}

extern "C" void* fn_02cdff68(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cdff70(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10490058, data_104910f4, data_101d9da8, Pointer,
                            data_1048999c, data_104899a0, data_101d9d98, Pointer, data_10487130,
                            data_10487158, data_101d9d88, Token, data_10485ed4, data_10486d3c,
                            data_101d9d78, Token, data_10485ed0, data_10486d38, data_101d9d68);

extern "C" bool fn_02cdff78(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
