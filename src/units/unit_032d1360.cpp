#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_032d17a0(void* object, unsigned flags);

extern "C" void fn_032d07d8(void* object, unsigned flags) {
    teardown::destroy<fn_032d17a0, 0, 0>(object, flags);
}

namespace {
struct Owner;
struct ClassInfo {
    char unknown_0[0x16C];
    void* (*get_target)(void*);
};
struct Owner {
    char unknown_0[0xE8];
    ClassInfo* info;
};
struct RegisteredPendingTarget {
    Owner* owner;
    char unknown_4[0x28];
    void* pending;
    unsigned char registered;
};
} // namespace

extern "C" void fn_032d2480(void*);

extern "C" void fn_034666c4(void*);

extern "C" void fn_03479bc8(void*, void*);

extern "C" void* data_1046fe50;

extern "C" void fn_032d11e0(void* self) {
    Owner* owner;
    void* target;
    void* pending;
    fn_032d2480(self);
    if (static_cast<RegisteredPendingTarget*>(self)->registered != 0) {
        owner = static_cast<RegisteredPendingTarget*>(self)->owner;
        target = owner->info->get_target(owner);
        if (target != 0) {
            fn_034666c4(target);
        }
        static_cast<RegisteredPendingTarget*>(self)->registered = 0;
    }
    pending = static_cast<RegisteredPendingTarget*>(self)->pending;
    if (pending != 0) {
        fn_03479bc8(data_1046fe50, pending);
        static_cast<RegisteredPendingTarget*>(self)->pending = 0;
    }
}

extern "C" bool fn_032d13b4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032d13c0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032d13cc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032d13d8(void* p) { return false; }

extern "C" bool fn_032d13e0(void* p) { return false; }

extern "C" bool fn_032d13e8(void* p) { return true; }

extern "C" bool fn_032d13f0(void* p) { return false; }

extern "C" bool fn_032d13f8(void* p) { return false; }

extern "C" bool fn_032d1400(void* p) { return true; }

extern "C" void* fn_032d140c(void*, void*) { return 0; }

extern "C" int fn_032d1414(const void*) { return 0; }

extern "C" bool fn_032d141c(void* p) { return true; }

extern "C" void* fn_032d1424(const void*) { return 0; }

extern "C" bool fn_032d142c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032d1440(void*) {}

extern "C" void* fn_032d1444(const void*, unsigned int) { return 0; }

extern "C" bool fn_032d144c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048fdf0, data_10492d04, data_102a9090, Pointer,
                            data_104895a0, data_104895a4, data_102a9000, Pointer, data_10485ed4,
                            data_10486d3c, data_102a8ff0, Pointer, data_10485ed0, data_10486d38,
                            data_102a8fe0);

extern "C" bool fn_032d1454(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
