#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cb7990(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02cb79e4(void* p) { return *((unsigned char*)p + 16); }

extern "C" unsigned char data_101d50b4[];

extern "C" unsigned char data_101d50e0[];

extern "C" unsigned char data_101d508c[];

extern "C" unsigned char data_101d50f4[];

extern "C" unsigned char data_101d5104[];

extern "C" unsigned char data_101d509c[];

extern "C" unsigned char data_101d50a8[];

extern "C" unsigned char data_101d5114[];

extern "C" unsigned char data_101d50c4[];

extern "C" unsigned char data_101d5124[];

extern "C" unsigned char data_101d50d0[];

extern "C" unsigned char data_101d5134[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

struct PlayerParashawlGlideBase {
    unsigned char unknown_0[20];
    void* params[12];
};

extern "C" void fn_02cb8a48(PlayerParashawlGlideBase* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_101d50b4;
    if (true) {
        fn_030e9be0(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d50e0;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d508c;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d50f4;
    }
    if (true) {
        fn_030e9be0(self, &self->params[3], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d5104;
    }
    if (true) {
        fn_030e9be0(self, &self->params[4], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d509c;
    }
    if (true) {
        fn_030e9be0(self, &self->params[5], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d50a8;
    }
    if (true) {
        fn_030e9be0(self, &self->params[6], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d5114;
    }
    if (true) {
        fn_030e9be0(self, &self->params[7], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d50c4;
    }
    if (true) {
        fn_030e9be0(self, &self->params[8], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d5124;
    }
    if (true) {
        fn_030e9be0(self, &self->params[9], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d50d0;
    }
    if (true) {
        fn_030e9be0(self, &self->params[10], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d5134;
    }
    fn_030e9be0(self, &self->params[11], &key);
}

extern "C" bool fn_02cb8e24(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02cb8e30(void* p) { return false; }

extern "C" bool fn_02cb8e38(void* p) { return false; }

extern "C" bool fn_02cb8e40(void* p) { return true; }

extern "C" bool fn_02cb8e48(void* p) { return true; }

extern "C" bool fn_02cb8e50(void* p) { return false; }

extern "C" bool fn_02cb8e58(void* p) { return false; }

extern "C" bool fn_02cb8e60(void* p) { return true; }

extern "C" void* fn_02cb8e6c(void*, void*) { return 0; }

extern "C" int fn_02cb8e74(const void*) { return 0; }

extern "C" bool fn_02cb8e7c(void* p) { return true; }

extern "C" void* fn_02cb8e84(const void*) { return 0; }

extern "C" bool fn_02cb8e8c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cb8ea0(void*) {}

extern "C" void* fn_02cb8ea4(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cb8eac(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ff70, data_10491010, data_101d5038, Pointer,
                            data_1048999c, data_104899a0, data_101d5028, Pointer, data_10487130,
                            data_10487158, data_101d5018, Token, data_10485ed4, data_10486d3c,
                            data_101d5008, Token, data_10485ed0, data_10486d38, data_101d4ff8);

extern "C" bool fn_02cb8eb4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
