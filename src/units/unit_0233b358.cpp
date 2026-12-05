#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0233b0f0(void* p) { return (char*)p + 20; }

extern "C" int data_100885c8;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0233aabc(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0233b0f8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0233aabc(storage, a);
    *(const void**)((char*)storage + 12) = &data_100885c8;
    void* member = (char*)storage + 32;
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

extern "C" void fn_0233ab60(void* object, unsigned flags);

extern "C" void fn_0233b18c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0233ab60, 0, 0>(object, release_flags);
}

extern "C" unsigned data_104b9930;

extern "C" float data_104b9934;

extern "C" float data_104b9938;

extern "C" unsigned data_104b993c;

extern "C" const float data_100885c0;

extern "C" const float data_100885c4;

extern "C" void fn_0233b358() {
    data_104b9930 = 0;
    data_104b9934 = data_100885c0;
    data_104b9938 = data_100885c4;
    data_104b993c = 0x8004efu;
}

extern "C" bool fn_0233b398(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0233b3a4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0233b3b0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0233b3bc(void* p) { return false; }

extern "C" bool fn_0233b3c4(void* p) { return false; }

extern "C" bool fn_0233b3cc(void* p) { return true; }

extern "C" bool fn_0233b3d4(void* p) { return false; }

extern "C" bool fn_0233b3dc(void* p) { return false; }

extern "C" bool fn_0233b3e4(void* p) { return true; }

extern "C" void* fn_0233b3f0(void*, void*) { return 0; }

extern "C" int fn_0233b3f8(const void*) { return 0; }

extern "C" bool fn_0233b400(void* p) { return true; }

extern "C" void* fn_0233b408(const void*) { return 0; }

extern "C" bool fn_0233b410(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0233b424(void*) {}

extern "C" void* fn_0233b428(const void*, unsigned int) { return 0; }

extern "C" bool fn_0233b5e0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489ed4, data_10489ed8, data_100885a4, Pointer,
                            data_10489ecc, data_10489ed0, data_10088594, Pointer, data_10485ed4,
                            data_10486d3c, data_10088584, Pointer, data_10485ed0, data_10486d38,
                            data_10088574);

extern "C" bool fn_0233b5e8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
