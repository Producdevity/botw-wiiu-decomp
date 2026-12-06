#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021e2c44(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_021e2c98(void* p) { return true; }

typedef signed char s8;

typedef unsigned char u8;

typedef float f32;

extern "C" void* fn_037966a8(void*);

namespace {
struct Source {
    unsigned char unknown_0[0xE0];
    f32 scale;
};

struct OwnerScaleState {
    void* owner;
    unsigned char unknown_4[7];
    u8 flags;
    unsigned char unknown_c[0x28];
    f32 scale;
    s8 dirty;
};
} // namespace

extern "C" void fn_021e2ca0(void* object) {
    Source* source;
    OwnerScaleState* self = static_cast<OwnerScaleState*>(object);

    self->dirty = 0;
    source = (Source*)fn_037966a8(self->owner);
    if (source != 0) {
        self->scale = source->scale;
    }
    self->flags |= 4;
}

extern "C" unsigned char data_1004acec[];

extern "C" unsigned char data_1004acc8[];

extern "C" unsigned char data_1004acb8[];

extern "C" unsigned char data_1004acfc[];

extern "C" unsigned char data_1004acdc[];

extern "C" unsigned char data_1004ad08[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

struct ForkAerialAcrobatics {
    unsigned char unknown_0[16];
    void* params[6];
};

extern "C" void fn_021e2f7c(ForkAerialAcrobatics* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_1004acec;
    if (true) {
        fn_030e9be0(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004acc8;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004acb8;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004acfc;
    }
    if (true) {
        fn_030e9be0(self, &self->params[3], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004acdc;
    }
    if (true) {
        fn_030e9be0(self, &self->params[4], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004ad08;
    }
    fn_030e9d18(self, &self->params[5], &key);
}

extern "C" bool fn_021e30c4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021e30d0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021e30dc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021e30e8(void* p) { return false; }

extern "C" bool fn_021e30f0(void* p) { return false; }

extern "C" bool fn_021e30f8(void* p) { return true; }

extern "C" bool fn_021e3100(void* p) { return false; }

extern "C" bool fn_021e3108(void* p) { return false; }

extern "C" bool fn_021e3110(void* p) { return true; }

extern "C" void* fn_021e311c(void*, void*) { return 0; }

extern "C" int fn_021e3124(const void*) { return 0; }

extern "C" bool fn_021e312c(void* p) { return true; }

extern "C" void* fn_021e3134(const void*) { return 0; }

extern "C" bool fn_021e313c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021e3150(void*) {}

extern "C" void* fn_021e3154(const void*, unsigned int) { return 0; }

extern "C" bool fn_021e315c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104887bc, data_104887c0, data_1004aca4, Token,
                            data_10485ed4, data_10486d3c, data_1004ac94, Token, data_10485ed0,
                            data_10486d38, data_1004ac84);

extern "C" bool fn_021e3164(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
