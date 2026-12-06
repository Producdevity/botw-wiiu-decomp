#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_021cc944(void*, const void*);

extern "C" unsigned char data_10089190[];

extern "C" void* fn_0233f7ac(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(76);
        if (!storage)
            return storage;
    }
    fn_021cc944(storage, arg);
    *(const void**)((char*)storage + 12) = data_10089190;
    return storage;
}

extern "C" void fn_021cca40(void* object, unsigned flags);

extern "C" void fn_0233f810(void* object, unsigned flags) {
    teardown::destroy<fn_021cca40, 0, 0>(object, flags);
}

extern "C" void fn_021cce40(void*);

namespace {
struct Target {
    char unknown_0[0x12];
    unsigned char flags;
};

struct Owner {
    char unknown_0[0x1C];
    int linked;
    char unknown_20[4];
    Target** targets;
};

struct OwnerTargetHolder {
    char unknown_0[0x330];
    Owner* owner;
};
} // namespace

extern "C" void fn_0233f870(void** self) {
    fn_021cce40(self);
    Owner* owner = static_cast<OwnerTargetHolder*>(*self)->owner;
    if (owner != 0) {
        Target** targets = 0;
        Target* target = 0;
        if (owner->linked != 0) {
            targets = owner->targets;
            target = *targets;
        }
        target->flags |= 0x20;
    }
}

extern "C" unsigned data_104b9ad0;

extern "C" float data_104b9ad4;

extern "C" float data_104b9ad8;

extern "C" unsigned data_104b9adc;

extern "C" const float data_10089188;

extern "C" const float data_1008918c;

extern "C" void fn_0233f8d4() {
    data_104b9ad0 = 0;
    data_104b9ad4 = data_10089188;
    data_104b9ad8 = data_1008918c;
    data_104b9adc = 0x8004efu;
}

extern "C" bool fn_0233f914(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0233f920(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0233f92c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0233f938(void*) { return false; }

extern "C" bool fn_0233f940(void*) { return false; }

extern "C" bool fn_0233f948(void* p) { return true; }

extern "C" bool fn_0233f950(void* p) { return false; }

extern "C" bool fn_0233f958(void* p) { return false; }

extern "C" bool fn_0233f960(void*) { return true; }

extern "C" void fn_0233f968(void*) {}

extern "C" void* fn_0233f96c(void*, void*) { return 0; }

extern "C" int fn_0233f974(const void*) { return 0; }

extern "C" bool fn_0233f97c(void*, void*, void*) { return true; }

extern "C" void* fn_0233f984(const void*) { return 0; }

extern "C" bool fn_0233f98c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0233f9a0(void*) {}

extern "C" void* fn_0233f9a4(const void*, unsigned int) { return 0; }

extern "C" bool fn_0233f9ac(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489f0c, data_10489f10, data_10089178, Pointer,
                            data_104880c0, data_104880c4, data_10089168, Pointer, data_10485ed4,
                            data_10486d3c, data_10089158, Pointer, data_10485ed0, data_10486d38,
                            data_10089148);

extern "C" bool fn_0233f9b4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
