#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/lookup_payload.h"

extern "C" int data_10048a04;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_021da4f4(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_021da19c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(148);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_021da4f4(storage, a);
    *(const void**)((char*)storage + 12) = &data_10048a04;
    void* member = (char*)storage + 140;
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

namespace {
struct Vtable {
    char unknown_0[0x1C];
    int (*method_1c)(void*);
};

struct VtableValueOwner {
    char unknown_0[0x8c];
    int value_8c;
    Vtable* vtable;
};
} // namespace

extern "C" void fn_021da62c(void*);

extern "C" void fn_037946f0(void*, int, int, int, int, float);

extern "C" float data_100489f8;

extern "C" void fn_021da29c(void* self) {
    long mode = 1;
    fn_021da62c(self);
    static_cast<VtableValueOwner*>(self)->vtable->method_1c(
        &static_cast<VtableValueOwner*>(self)->value_8c);
    fn_037946f0(self, static_cast<VtableValueOwner*>(self)->value_8c, mode, 0, 0, data_100489f8);
}

extern "C" bool fn_021da358(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021da364(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021da370(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021da37c(void* p) { return false; }

extern "C" bool fn_021da384(void* p) { return false; }

extern "C" bool fn_021da38c(void* p) { return true; }

extern "C" bool fn_021da394(void* p) { return false; }

extern "C" bool fn_021da39c(void* p) { return false; }

extern "C" bool fn_021da3a4(void* p) { return true; }

extern "C" void* fn_021da3b0(void*, void*) { return 0; }

extern "C" int fn_021da3b8(const void*) { return 0; }

extern "C" bool fn_021da3c0(void* p) { return true; }

extern "C" void* fn_021da3c8(const void*) { return 0; }

extern "C" bool fn_021da3d0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021da3e4(void*) {}

extern "C" void* fn_021da3e8(const void*, unsigned int) { return 0; }

extern "C" bool fn_021da3f0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104886e4, data_104886e8, data_100489e8, Pointer,
                            data_104879ac, data_104879a8, data_100489d8, Pointer, data_10485ed4,
                            data_10486d3c, data_100489c8, Pointer, data_10485ed0, data_10486d38,
                            data_100489b8);

extern "C" bool fn_021da3f8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" bool fn_021da624(void* p) { return true; }

extern "C" int fn_021dac5c() { return 0; }

extern "C" void fn_02b616bc(void*, void*);

extern "C" void fn_02b616f0(void*, void*);

extern "C" int fn_02b61950(void*, void*);

extern "C" void fn_021db090(void** object) {
    void* context = *object;
    fn_02b616f0((char*)object + 0x84, context);
    fn_02b616bc((char*)object + 0x84, (void*)fn_02b61950((char*)object + 0x84, context));
}

extern "C" bool fn_021db504(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_021db548(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021db554(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021db560(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021db56c(void* p) { return false; }

extern "C" bool fn_021db574(void* p) { return false; }

extern "C" bool fn_021db57c(void* p) { return true; }

extern "C" bool fn_021db584(void* p) { return false; }

extern "C" bool fn_021db58c(void* p) { return false; }

extern "C" bool fn_021db594(void* p) { return true; }

extern "C" void* fn_021db5a0(void*, void*) { return 0; }

extern "C" int fn_021db5a8(const void*) { return 0; }

extern "C" bool fn_021db5b0(void* p) { return true; }

extern "C" void* fn_021db5b8(const void*) { return 0; }

extern "C" bool fn_021db5c0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021db5d4(void*) {}

extern "C" void* fn_021db5d8(const void*, unsigned int) { return 0; }

extern "C" bool fn_021db770(void*, const void*) { return true; }
