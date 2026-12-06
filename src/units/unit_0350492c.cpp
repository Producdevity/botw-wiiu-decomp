#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0350defc(void*, const void*);

extern "C" unsigned char data_102d23fc[];

extern "C" void* fn_03504820(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    fn_0350defc(storage, arg);
    *(const void**)((char*)storage + 12) = data_102d23fc;
    return storage;
}

extern "C" void fn_0350dfd4(void* object, unsigned flags);

extern "C" void fn_03504884(void* object, unsigned flags) {
    teardown::destroy<fn_0350dfd4, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_0350e33c(void*);

namespace {
struct Target {
    unsigned char unknown_0[0x2C0];
    s32 flags;
};

struct TargetFlagSetTarget {
    unsigned char unknown_0[0x24];
    Target* target;
};
} // namespace

extern "C" void fn_035048dc(void* object) {
    fn_0350e33c(object);
    Target* target = static_cast<TargetFlagSetTarget*>(object)->target;
    if (target != 0) {
        target->flags |= 0x400;
    }
}

extern "C" unsigned data_105559a8;

extern "C" float data_105559ac;

extern "C" float data_105559b0;

extern "C" unsigned data_105559b4;

extern "C" const float data_102d23f4;

extern "C" const float data_102d23f8;

extern "C" void fn_0350492c() {
    data_105559a8 = 0;
    data_105559ac = data_102d23f4;
    data_105559b0 = data_102d23f8;
    data_105559b4 = 0x8004efu;
}

extern "C" bool fn_0350496c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03504978(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03504984(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_03504990(void*) { return false; }

extern "C" bool fn_03504998(void*) { return false; }

extern "C" bool fn_035049a0(void* p) { return true; }

extern "C" bool fn_035049a8(void* p) { return false; }

extern "C" bool fn_035049b0(void* p) { return false; }

extern "C" bool fn_035049b8(void*) { return true; }

extern "C" void fn_035049c0(void*) {}

extern "C" void* fn_035049c4(void*, void*) { return 0; }

extern "C" int fn_035049cc(const void*) { return 0; }

extern "C" bool fn_035049d4(void*, void*, void*) { return true; }

extern "C" void* fn_035049dc(const void*) { return 0; }

extern "C" bool fn_035049e4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_035049f8(void*) {}

extern "C" void* fn_035049fc(const void*, unsigned int) { return 0; }

extern "C" bool fn_03504a04(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048fe1c, data_10494060, data_102d23e4, Pointer,
                            data_1048fe18, data_1049405c, data_102d23d4, Pointer, data_10485ed4,
                            data_10486d3c, data_102d23c4, Pointer, data_10485ed0, data_10486d38,
                            data_102d23b4);

extern "C" bool fn_03504a0c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
