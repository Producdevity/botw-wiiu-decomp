#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02ca910c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02ca9160(void* p) { return *((unsigned char*)p + 16); }

extern "C" unsigned char data_101d30f4[];

extern "C" unsigned char data_101d3100[];

extern "C" unsigned char data_101d3118[];

extern "C" unsigned char data_101d310c[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

struct PlayerLandDamage {
    unsigned char unknown_0[20];
    void* params[4];
};

extern "C" void fn_02ca94ac(PlayerLandDamage* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_101d30f4;
    if (true) {
        fn_030e9be0(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d3100;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d3118;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d310c;
    }
    fn_030e9b44(self, &self->params[3], &key);
}

extern "C" bool fn_02ca9788(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02ca9794(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02ca97a0(void* p) { return false; }

extern "C" bool fn_02ca97a8(void* p) { return false; }

extern "C" bool fn_02ca97b0(void* p) { return true; }

extern "C" bool fn_02ca97b8(void* p) { return true; }

extern "C" bool fn_02ca97c0(void* p) { return false; }

extern "C" bool fn_02ca97c8(void* p) { return false; }

extern "C" bool fn_02ca97d0(void* p) { return true; }

extern "C" void* fn_02ca97dc(void*, void*) { return 0; }

extern "C" int fn_02ca97e4(const void*) { return 0; }

extern "C" bool fn_02ca97ec(void* p) { return true; }

extern "C" void* fn_02ca97f4(const void*) { return 0; }

extern "C" bool fn_02ca97fc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02ca9810(void*) {}

extern "C" void* fn_02ca9814(const void*, unsigned int) { return 0; }

extern "C" bool fn_02ca981c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ff9c, data_1049103c, data_101d30b8, Pointer,
                            data_1048999c, data_104899a0, data_101d30a8, Pointer, data_10487130,
                            data_10487158, data_101d3098, Token, data_10485ed4, data_10486d3c,
                            data_101d3088, Token, data_10485ed0, data_10486d38, data_101d3078);

extern "C" bool fn_02ca9824(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
