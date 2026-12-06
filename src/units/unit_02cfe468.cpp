#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/buffered_safe_string.h"
#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cfc4f0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02cfc544(const unsigned char*) { return true; }

extern "C" unsigned char data_101ddf24[];

extern "C" unsigned char data_101ddef4[];

extern "C" unsigned char data_101ddee8[];

extern "C" unsigned char data_101ddf0c[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

struct PlayerZoraRide {
    unsigned char unknown_0[20];
    void* params[4];
};

extern "C" void fn_02cfe3b4(PlayerZoraRide* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_101ddf24;
    if (true) {
        fn_030e9be0(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101ddef4;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101ddee8;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101ddf0c;
    }
    fn_030e9be0(self, &self->params[3], &key);
}

extern "C" void fn_02cfe690(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02cfe6a4(const SafeString* self, const SafeString* other) {
    safe_string_assure_termination(self);
    if (safe_string_cstr(self) == safe_string_cstr(other))
        return true;
    for (int i = 0; i <= 0x80000; i++) {
        if (self->string[i] != other->string[i])
            return false;
        if (self->string[i] == (char)data_10263a00[0])
            return true;
    }
    return false;
}

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Context {
    void* payload;
    const void* dispatch;
};
} // namespace

extern "C" void* fn_02cfe78c(void* memory, void* payload) {
    __schedule_barrier();
    if (!memory) {
        memory = fn_0308e578(sizeof(Context));
        if (!memory)
            return memory;
    }
    Context* context = static_cast<Context*>(memory);
    context->payload = payload;
    context->dispatch = &data_10263910;
    return memory;
}

extern "C" bool fn_02cfe7dc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cfe7e8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cfe7f4(void* p) { return false; }

extern "C" bool fn_02cfe7fc(void* p) { return false; }

extern "C" bool fn_02cfe804(void* p) { return true; }

extern "C" bool fn_02cfe80c(void* p) { return true; }

extern "C" bool fn_02cfe814(void* p) { return false; }

extern "C" bool fn_02cfe81c(void* p) { return false; }

extern "C" bool fn_02cfe824(void* p) { return true; }

extern "C" void* fn_02cfe830(void*, void*) { return 0; }

extern "C" int fn_02cfe838(const void*) { return 0; }

extern "C" bool fn_02cfe840(void* p) { return true; }

extern "C" void* fn_02cfe848(const void*) { return 0; }

extern "C" bool fn_02cfe850(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cfe864(void*) {}

extern "C" void* fn_02cfe868(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cfe870(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104900dc, data_10491180, data_101dddf8, Pointer,
                            data_1048999c, data_104899a0, data_101ddde8, Pointer, data_10487130,
                            data_10487158, data_101dddd8, Token, data_10485ed4, data_10486d3c,
                            data_101dddc8, Token, data_10485ed0, data_10486d38, data_101dddb8);

extern "C" bool fn_02cfe888(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
