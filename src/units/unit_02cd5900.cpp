#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cd4a60(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02cd4ab4(const unsigned char*) { return false; }

extern "C" void fn_02cd4abc(void*) {}

typedef unsigned char u8;

typedef int s32;

extern "C" int fn_02de42bc(void*, int);

namespace {
struct Context {
    char unknown_0[0x1298];
    void* manager;
};

struct ForcedContextGate {
    Context* context;
    char unknown_4[0xC];
    u8 forced;
};
} // namespace

extern "C" u8 fn_02cd4b68(void* object) {
    ForcedContextGate* self = static_cast<ForcedContextGate*>(object);
    s32 result = 1;

    if (self->forced == 0 && fn_02de42bc(self->context->manager, 2) == 0) {
        result = 0;
    }
    return result;
}

extern "C" unsigned char data_101d872c[];

extern "C" unsigned char data_101d8718[];

extern "C" unsigned char data_101d8740[];

extern "C" unsigned char data_101d8754[];

extern "C" unsigned char data_101d8768[];

extern "C" unsigned char data_101d8778[];

extern "C" unsigned char data_101d8788[];

extern "C" unsigned char data_101d8798[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

struct PlayerSlide {
    unsigned char unknown_0[20];
    void* params[8];
};

extern "C" void fn_02cd57cc(PlayerSlide* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_101d872c;
    if (true) {
        fn_030e9be0(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d8718;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d8740;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d8754;
    }
    if (true) {
        fn_030e9be0(self, &self->params[3], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d8768;
    }
    if (true) {
        fn_030e9be0(self, &self->params[4], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d8778;
    }
    if (true) {
        fn_030e9be0(self, &self->params[5], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d8788;
    }
    if (true) {
        fn_030e9be0(self, &self->params[6], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d8798;
    }
    fn_030e9be0(self, &self->params[7], &key);
}

extern "C" bool fn_02cd5b28(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cd5b34(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cd5b40(void* p) { return false; }

extern "C" bool fn_02cd5b48(void* p) { return false; }

extern "C" bool fn_02cd5b50(void* p) { return true; }

extern "C" bool fn_02cd5b58(void* p) { return true; }

extern "C" bool fn_02cd5b60(void* p) { return false; }

extern "C" bool fn_02cd5b68(void* p) { return false; }

extern "C" bool fn_02cd5b70(void* p) { return true; }

extern "C" void* fn_02cd5b7c(void*, void*) { return 0; }

extern "C" int fn_02cd5b84(const void*) { return 0; }

extern "C" bool fn_02cd5b8c(void* p) { return true; }

extern "C" void* fn_02cd5b94(const void*) { return 0; }

extern "C" bool fn_02cd5b9c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cd5bb0(void*) {}

extern "C" void* fn_02cd5bb4(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cd5bbc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10490020, data_104910c0, data_101d8690, Pointer,
                            data_1048999c, data_104899a0, data_101d8680, Pointer, data_10487130,
                            data_10487158, data_101d8670, Token, data_10485ed4, data_10486d3c,
                            data_101d8660, Token, data_10485ed0, data_10486d38, data_101d8650);

extern "C" bool fn_02cd5bc4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
