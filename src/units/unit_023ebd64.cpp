#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_100a7298;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_023ea75c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_023eb940(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(116);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_023ea75c(storage, a);
    *(const void**)((char*)storage + 12) = &data_100a7298;
    void* member = (char*)storage + 108;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

extern "C" void fn_023ea85c(void* object, unsigned flags);

extern "C" void fn_023eb9d4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_023ea85c, 0, 0>(object, release_flags);
}

namespace {
struct Vtable {
    char unknown_0[0x1C];
    int (*method_1c)(void*);
};

struct VirtualValueSource {
    char unknown_0[0x6c];
    int value_6c;
    Vtable* vtable;
};
} // namespace

extern "C" void fn_023ea8b8(void*);

extern "C" void fn_037946f0(void*, int, int, int, int, float);

extern "C" float data_100a728c;

extern "C" void fn_023eba2c(void* self) {
    long mode = 1;
    fn_023ea8b8(self);
    static_cast<VirtualValueSource*>(self)->vtable->method_1c(
        &static_cast<VirtualValueSource*>(self)->value_6c);
    fn_037946f0(self, static_cast<VirtualValueSource*>(self)->value_6c, mode, 0, 0, data_100a728c);
}

extern "C" bool fn_023ebae8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023ebaf4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023ebb00(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023ebb0c(void* p) { return false; }

extern "C" bool fn_023ebb14(void* p) { return false; }

extern "C" bool fn_023ebb1c(void* p) { return true; }

extern "C" bool fn_023ebb24(void* p) { return false; }

extern "C" bool fn_023ebb2c(void* p) { return false; }

extern "C" bool fn_023ebb34(void* p) { return true; }

extern "C" void* fn_023ebb40(void*, void*) { return 0; }

extern "C" int fn_023ebb48(const void*) { return 0; }

extern "C" bool fn_023ebb50(void* p) { return true; }

extern "C" void* fn_023ebb58(const void*) { return 0; }

extern "C" bool fn_023ebb60(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023ebb74(void*) {}

extern "C" void* fn_023ebb78(const void*, unsigned int) { return 0; }

extern "C" bool fn_023ebb80(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a860, data_1048a864, data_100a727c, Pointer,
                            data_1048a85c, data_1048a858, data_100a726c, Pointer, data_10485ed4,
                            data_10486d3c, data_100a725c, Pointer, data_10485ed0, data_10486d38,
                            data_100a724c);

extern "C" bool fn_023ebb88(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_022c5338(void*, const void*);

extern "C" unsigned char data_100a7410[];

extern "C" void* fn_023ebc84(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(92);
        if (!storage)
            return storage;
    }
    fn_022c5338(storage, arg);
    *(const void**)((char*)storage + 12) = data_100a7410;
    return storage;
}

extern "C" unsigned data_104c3f50;

extern "C" float data_104c3f54;

extern "C" float data_104c3f58;

extern "C" unsigned data_104c3f5c;

extern "C" const float data_100a7408;

extern "C" const float data_100a740c;

extern "C" void fn_023ebd64() {
    data_104c3f50 = 0;
    data_104c3f54 = data_100a7408;
    data_104c3f58 = data_100a740c;
    data_104c3f5c = 0x8004efu;
}

extern "C" bool fn_023ebda4(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_023ebdb0(void*) { return false; }

extern "C" bool fn_023ebdb8(void*) { return false; }

extern "C" bool fn_023ebdc0(void* p) { return true; }

extern "C" bool fn_023ebdc8(void*, void*) { return true; }

extern "C" void fn_023ebdd0(void*) {}

extern "C" bool fn_023ebdd4(void* p) { return false; }

extern "C" bool fn_023ebddc(void* p) { return false; }

extern "C" bool fn_023ebde4(void*) { return true; }

extern "C" void fn_023ebdec(void*) {}

extern "C" void* fn_023ebdf0(void*, void*) { return 0; }

extern "C" int fn_023ebdf8(const void*) { return 0; }

extern "C" bool fn_023ebe00(void*, void*, void*) { return true; }

extern "C" void* fn_023ebe08(const void*) { return 0; }

extern "C" bool fn_023ebe10(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023ebe24(void*) {}

extern "C" void* fn_023ebe28(const void*, unsigned int) { return 0; }

extern "C" bool fn_023ebe30(void*, const void*) { return true; }

extern "C" bool fn_023ebe3c(void* p) { return true; }

extern "C" bool fn_023ebe50(void* p) { return true; }
