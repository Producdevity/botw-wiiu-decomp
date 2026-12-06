#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02befa70(void* p) { *((unsigned char*)p + 0) = 0; }

extern "C" void fn_02befa7c(unsigned char* object, unsigned int bits) {
    *object = static_cast<unsigned char>(*object | bits);
}

namespace {
struct Vtable {
    char unknown_0[0x154];
    void (*method_154)(void*, int);
};

struct StateVtableTarget {
    char unknown_0[0xC];
    Vtable* vtable;
    char unknown_10[0x12C];
    unsigned char state[1];
};
} // namespace

extern "C" void fn_02befa70(void* p);

extern "C" void fn_02befa7c(unsigned char* object, unsigned int bits);

extern "C" void fn_02befa8c(void* self, int value) {
    StateVtableTarget* object = static_cast<StateVtableTarget*>(self);
    fn_02befa70(object->state);
    fn_02befa7c(object->state, 1);
    object->vtable->method_154(self, value);
}

extern "C" void fn_02befbb0(void* object, void* other) {
    *(unsigned char*)object = *(unsigned char*)other;
}

extern "C" void fn_02befec0(void* p, unsigned char mask) { *((unsigned char*)p + 0) &= ~mask; }

extern "C" void fn_02bf152c(void* object) {
    *(float*)((char*)object + 188) = *(float*)((char*)object + 180);
}

extern "C" void fn_02bf2028(void* object, void* other) {
    if (other) {
        *(int*)object = *(int*)other;
    }
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02bf215c(void*, const void*);

extern "C" unsigned char data_101bc430[];

extern "C" void* fn_02bf2274(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(68);
        if (!storage)
            return storage;
    }
    fn_02bf215c(storage, arg);
    *(const void**)((char*)storage + 64) = data_101bc430;
    return storage;
}

extern "C" unsigned char data_101bc5f4[];

extern "C" void* fn_02bf22d8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(68);
        if (!storage)
            return storage;
    }
    fn_02bf215c(storage, arg);
    *(const void**)((char*)storage + 64) = data_101bc5f4;
    return storage;
}

extern "C" bool fn_02bf2720(void* p, unsigned mask) {
    unsigned char bits = mask;
    return (*(unsigned char*)((char*)p + 0) & bits) != 0;
}

extern "C" bool fn_02bf2a14(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bf2a20(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02bf2a2c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02bf2a38(void* p) { return false; }

extern "C" bool fn_02bf2a40(void* p) { return false; }

extern "C" bool fn_02bf2a48(void* p) { return true; }

extern "C" bool fn_02bf2a50(void* p) { return false; }

extern "C" bool fn_02bf2a58(void* p) { return false; }

extern "C" bool fn_02bf2a60(void* p) { return true; }

extern "C" void* fn_02bf2a6c(void*, void*) { return 0; }

extern "C" int fn_02bf2a74(const void*) { return 0; }

extern "C" bool fn_02bf2a7c(void* p) { return true; }

extern "C" void* fn_02bf2a84(const void*) { return 0; }

extern "C" bool fn_02bf2a8c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02bf2aa0(void*) {}

extern "C" void* fn_02bf2aa4(const void*, unsigned int) { return 0; }

extern "C" bool fn_02bf2aac(void*, const void*) { return true; }

extern "C" bool fn_02bf2ab8(void* p) { return false; }

extern "C" bool fn_02bf2ac0(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048fc90, data_104905f4, data_101bc3f8, Pointer,
                            data_1048fbdc, data_10490534, data_101bc3e8, Pointer, data_10485ed4,
                            data_10486d3c, data_101bc3d8, Pointer, data_10485ed0, data_10486d38,
                            data_101bc3c8);

extern "C" bool fn_02bf2ac8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" bool fn_02bf2bc4(void* p) { return true; }

extern "C" const float data_101bc46c;

extern "C" float fn_02bf2bd0(void* p) { return data_101bc46c; }

extern "C" float fn_02bf2bdc(void* p) { return data_101bc46c; }
