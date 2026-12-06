#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_023fe8ec(void*, const void*);

extern "C" unsigned char data_100aa898[];

extern "C" void* fn_02402068(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    fn_023fe8ec(storage, arg);
    *(const void**)((char*)storage + 12) = data_100aa898;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_024020cc(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

typedef int s32;

extern "C" void fn_023fe96c(void*);

namespace {
struct Target {
    char unknown_0[8];
    void* const* vtable;
};
struct VirtualSlotDispatchTarget {
    char unknown_0[0xC];
    void* const* vtable;
};
} // namespace

extern "C" void fn_024021d8(void* object) {
    fn_023fe96c(object);
    void* target = reinterpret_cast<void* (*)(void*)>(
        static_cast<VirtualSlotDispatchTarget*>(object)->vtable[65])(object);
    ((s32 (*)())((Target*)target)->vtable[19])();
}

extern "C" void fn_023fec98(void*);

extern "C" void fn_02402228(void* object) {
    fn_023fec98(object);
    void* target = reinterpret_cast<void* (*)(void*)>(
        static_cast<VirtualSlotDispatchTarget*>(object)->vtable[65])(object);
    ((s32 (*)())((Target*)target)->vtable[21])();
}

extern "C" void fn_023fea2c(void*);

extern "C" void fn_02402278(void* object) {
    fn_023fea2c(object);
    void* target = reinterpret_cast<void* (*)(void*)>(
        static_cast<VirtualSlotDispatchTarget*>(object)->vtable[65])(object);
    ((s32 (*)())((Target*)target)->vtable[23])();
}

extern "C" unsigned data_104c4d00;

extern "C" float data_104c4d04;

extern "C" float data_104c4d08;

extern "C" unsigned data_104c4d0c;

extern "C" const float data_100aa890;

extern "C" const float data_100aa894;

extern "C" void fn_024022c8() {
    data_104c4d00 = 0;
    data_104c4d04 = data_100aa890;
    data_104c4d08 = data_100aa894;
    data_104c4d0c = 0x8004efu;
}

extern "C" bool fn_02402308(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02402314(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02402320(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0240232c(void* p) { return false; }

extern "C" bool fn_02402334(void* p) { return false; }

extern "C" bool fn_0240233c(void* p) { return true; }

extern "C" bool fn_02402344(void* p) { return false; }

extern "C" bool fn_0240234c(void* p) { return false; }

extern "C" bool fn_02402354(void* p) { return true; }

extern "C" void* fn_02402360(void*, void*) { return 0; }

extern "C" int fn_02402368(const void*) { return 0; }

extern "C" bool fn_02402370(void* p) { return true; }

extern "C" void* fn_02402378(const void*) { return 0; }

extern "C" bool fn_02402380(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02402394(void*) {}

extern "C" void* fn_02402398(const void*, unsigned int) { return 0; }

extern "C" bool fn_024023a0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10487744, data_10487748, data_100aa880, Pointer,
                            data_10487388, data_10487384, data_100aa870, Pointer, data_10487130,
                            data_10487158, data_100aa860, Token, data_10485ed4, data_10486d3c,
                            data_100aa850, Token, data_10485ed0, data_10486d38, data_100aa840);

extern "C" bool fn_024023a8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
