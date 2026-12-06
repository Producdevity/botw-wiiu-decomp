#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

extern "C" bool fn_024309a0(const unsigned char*) { return false; }

extern "C" bool fn_024309a8(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02437f54(void*, const void*);

extern "C" unsigned char data_100b3df0[];

extern "C" void* fn_024309b0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(96);
        if (!storage)
            return storage;
    }
    fn_02437f54(storage, arg);
    *(const void**)((char*)storage + 12) = data_100b3df0;
    return storage;
}

typedef int s32;

typedef float f32;

extern "C" void fn_02438238(void*);

extern "C" void fn_037946f0(void*, int, int, int, int, float);

extern "C" f32 data_100b3dd8;

extern "C" s32 data_100b3ddc;

extern "C" void fn_02430a14(void* object) {
    fn_02438238(object);
    fn_037946f0(object, (s32)&data_100b3ddc, 1, 0, 0, data_100b3dd8);
}

extern "C" bool fn_02430a64(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02430a70(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02430a7c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02430a88(void*) { return false; }

extern "C" bool fn_02430a90(void*) { return false; }

extern "C" bool fn_02430a98(void* p) { return true; }

extern "C" bool fn_02430aa0(void*, void*) { return true; }

extern "C" bool fn_02430aa8(void* p) { return false; }

extern "C" bool fn_02430ab0(void* p) { return false; }

extern "C" bool fn_02430ab8(void*) { return true; }

extern "C" void fn_02430ac0(void*) {}

extern "C" void* fn_02430ac4(void*, void*) { return 0; }

extern "C" int fn_02430acc(const void*) { return 0; }

extern "C" bool fn_02430ad4(void*, void*, void*) { return true; }

extern "C" void* fn_02430adc(const void*) { return 0; }

extern "C" bool fn_02430ae4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02430af8(void*) {}

extern "C" void* fn_02430afc(const void*, unsigned int) { return 0; }

extern "C" bool fn_02430b04(void*, const void*) { return true; }

extern "C" bool fn_02430b70(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104892fc, data_104892f8, data_100b3dc8, Pointer,
                            data_10489210, data_1048920c, data_100b3db8, Pointer, data_10487130,
                            data_10487158, data_100b3da8, Token, data_10485ed4, data_10486d3c,
                            data_100b3d98, Token, data_10485ed0, data_10486d38, data_100b3d88);

extern "C" bool fn_02430b78(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02430cb8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void fn_020e0cd4(void* object, unsigned flags);

extern "C" void fn_02430d9c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_020e0cd4, 0, 0>(object, release_flags);
}

namespace {
struct OwnerPositionContext {
    void* owner;
    char unknown_4[0x74];
    char position[0x24];
    f32 radius;
    f32 maxRadius;
    char unknown_a4[4];
    s32 state;
};

struct Owner {
    char unknown_0[0x268];
    char bounds[1];
};
} // namespace

extern "C" void fn_020e0d38(void*);

extern "C" void fn_02b7f998(float*, void*);

extern "C" float fn_03c6fcf0(const float*);

extern "C" void fn_02430df4(void* self) {
    OwnerPositionContext* object = static_cast<OwnerPositionContext*>(self);
    fn_020e0d38(self);
    object->state = 0;
    fn_02b7f998((float*)object->position, object->owner);
    f32 radius = fn_03c6fcf0((const float*)((Owner*)object->owner)->bounds);
    object->radius = radius;
    object->maxRadius = radius;
}

extern "C" bool fn_0243143c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02431448(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02431454(void* p) { return false; }

extern "C" bool fn_0243145c(void* p) { return false; }

extern "C" bool fn_02431464(void* p) { return true; }

extern "C" bool fn_0243146c(void* p) { return false; }

extern "C" bool fn_02431474(void* p) { return false; }

extern "C" bool fn_0243147c(void* p) { return true; }

extern "C" void* fn_02431488(void*, void*) { return 0; }

extern "C" int fn_02431490(const void*) { return 0; }

extern "C" bool fn_02431498(void* p) { return true; }

extern "C" void* fn_024314a0(const void*) { return 0; }

extern "C" bool fn_024314a8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_024314bc(void*) {}

extern "C" void* fn_024314c0(const void*, unsigned int) { return 0; }

extern "C" bool fn_024314c8(void*, const void*) { return true; }

extern "C" bool fn_024314d0(const unsigned char*) { return false; }
