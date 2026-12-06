#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/lookup_payload.h"

extern "C" int data_100a6f5c;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_023e92ac(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_023ea418(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(92);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_023e92ac(storage, a);
    *(const void**)((char*)storage + 12) = &data_100a6f5c;
    void* member = (char*)storage + 84;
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

extern "C" void fn_023e9364(void* object, unsigned flags);

extern "C" void fn_023ea4ac(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_023e9364, 0, 0>(object, release_flags);
}

namespace {
struct Vtable {
    char unknown_0[0x1C];
    int (*method_1c)(void*);
};

struct VirtualValueSource {
    char unknown_0[0x54];
    int value_54;
    Vtable* vtable;
};
} // namespace

extern "C" void fn_023e93c0(void*);

extern "C" void fn_037946f0(void*, int, int, int, int, float);

extern "C" float data_100a6f50;

extern "C" void fn_023ea504(void* self) {
    long mode = 1;
    fn_023e93c0(self);
    static_cast<VirtualValueSource*>(self)->vtable->method_1c(
        &static_cast<VirtualValueSource*>(self)->value_54);
    fn_037946f0(self, static_cast<VirtualValueSource*>(self)->value_54, mode, 0, 0, data_100a6f50);
}

extern "C" bool fn_023ea5c0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023ea5cc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023ea5d8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023ea5e4(void* p) { return false; }

extern "C" bool fn_023ea5ec(void* p) { return false; }

extern "C" bool fn_023ea5f4(void* p) { return true; }

extern "C" bool fn_023ea5fc(void* p) { return false; }

extern "C" bool fn_023ea604(void* p) { return false; }

extern "C" bool fn_023ea60c(void* p) { return true; }

extern "C" void* fn_023ea618(void*, void*) { return 0; }

extern "C" int fn_023ea620(const void*) { return 0; }

extern "C" bool fn_023ea628(void* p) { return true; }

extern "C" void* fn_023ea630(const void*) { return 0; }

extern "C" bool fn_023ea638(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023ea64c(void*) {}

extern "C" void* fn_023ea650(const void*, unsigned int) { return 0; }

extern "C" bool fn_023ea658(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a850, data_1048a854, data_100a6f40, Pointer,
                            data_1048a84c, data_1048a848, data_100a6f30, Pointer, data_10485ed4,
                            data_10486d3c, data_100a6f20, Pointer, data_10485ed0, data_10486d38,
                            data_100a6f10);

extern "C" bool fn_023ea660(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023ea85c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_023ea8b0(void* p) { return true; }

extern "C" bool fn_023eb610(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_023eb654(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023eb660(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023eb66c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023eb678(void* p) { return false; }

extern "C" bool fn_023eb680(void* p) { return false; }

extern "C" bool fn_023eb688(void* p) { return true; }

extern "C" bool fn_023eb690(void* p) { return false; }

extern "C" bool fn_023eb698(void* p) { return false; }

extern "C" bool fn_023eb6a0(void* p) { return true; }

extern "C" void* fn_023eb6ac(void*, void*) { return 0; }

extern "C" int fn_023eb6b4(const void*) { return 0; }

extern "C" bool fn_023eb6bc(void* p) { return true; }

extern "C" void* fn_023eb6c4(const void*) { return 0; }

extern "C" bool fn_023eb6cc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023eb6e0(void*) {}

extern "C" void* fn_023eb6e4(const void*, unsigned int) { return 0; }

extern "C" bool fn_023eb87c(void*, const void*) { return true; }
