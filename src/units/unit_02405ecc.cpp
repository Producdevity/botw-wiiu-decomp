#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0240794c(void*, const void*);

extern "C" unsigned char data_100ab610[];

extern "C" void* fn_02405508(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(228);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0240794c(storage, a);
    *(const void**)((char*)storage + 12) = data_100ab610;
    *(unsigned*)((char*)storage + 224) = 0;
    return storage;
}

extern "C" void fn_02407a34(void* object, unsigned flags);

extern "C" void fn_02405574(void* object, unsigned flags) {
    teardown::destroy<fn_02407a34, 0, 0>(object, flags);
}

extern "C" void fn_02408408(int);

extern "C" float data_100ab5f0;

namespace {
struct Target {
    char unknown_0[0x114];
    float value;
};
struct VTable {
    char unknown_0[0x30C];
    void* (*get_target)(void*);
};
struct VirtualMethodTarget {
    char unknown_0[0xE8];
    VTable* vtable;
};
} // namespace

extern "C" void fn_02405dc8(void** self) {
    void** owner = self;
    void* object = *owner;
    VTable* vtable = static_cast<VirtualMethodTarget*>(object)->vtable;
    void* target = vtable->get_target(object);
    if (target != 0) {
        ((Target*)target)->value = data_100ab5f0;
    }
    fn_02408408((int)self);
}

extern "C" bool fn_024060f4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02406100(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0240610c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02406118(void*) { return false; }

extern "C" bool fn_02406120(void*) { return false; }

extern "C" bool fn_02406128(void* p) { return true; }

extern "C" bool fn_02406130(void* p) { return false; }

extern "C" bool fn_02406138(void* p) { return false; }

extern "C" bool fn_02406140(void*) { return true; }

extern "C" void fn_02406148(void*) {}

extern "C" void* fn_0240614c(void*, void*) { return 0; }

extern "C" int fn_02406154(const void*) { return 0; }

extern "C" bool fn_0240615c(void*, void*, void*) { return true; }

extern "C" void* fn_02406164(const void*) { return 0; }

extern "C" bool fn_0240616c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02406180(void*) {}

extern "C" void* fn_02406184(const void*, unsigned int) { return 0; }

extern "C" bool fn_0240618c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048aa2c, data_1048aa28, data_100ab5b0, Pointer,
                            data_1048aa24, data_1048aa20, data_100ab5a0, Pointer, data_10485ed4,
                            data_10486d3c, data_100ab590, Pointer, data_10485ed0, data_10486d38,
                            data_100ab580);

extern "C" bool fn_02406194(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
