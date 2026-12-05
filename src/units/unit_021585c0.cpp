#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_100304e4;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_031123d0(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_021583b4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_031123d0(storage, a);
    *(const void**)((char*)storage + 12) = &data_100304e4;
    void* member = (char*)storage + 16;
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

extern "C" void fn_03112434(void* object, unsigned flags);

extern "C" void fn_02158448(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03112434, 0, 0>(object, release_flags);
}

extern "C" unsigned data_104a2b98;

extern "C" float data_104a2b9c;

extern "C" float data_104a2ba0;

extern "C" unsigned data_104a2ba4;

extern "C" const float data_100304dc;

extern "C" const float data_100304e0;

extern "C" void fn_021585c0() {
    data_104a2b98 = 0;
    data_104a2b9c = data_100304dc;
    data_104a2ba0 = data_100304e0;
    data_104a2ba4 = 0x8004efu;
}

extern "C" bool fn_02158600(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0215860c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02158618(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02158624(void* p) { return false; }

extern "C" bool fn_0215862c(void* p) { return false; }

extern "C" bool fn_0215863c(void* p) { return false; }

extern "C" bool fn_02158644(void* p) { return false; }

extern "C" bool fn_0215864c(void* p) { return true; }

extern "C" void* fn_02158658(void*, void*) { return 0; }

extern "C" int fn_02158660(const void*) { return 0; }

extern "C" bool fn_02158668(void* p) { return true; }

extern "C" void* fn_02158670(const void*) { return 0; }

extern "C" bool fn_02158678(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0215868c(void*) {}

extern "C" void* fn_02158690(const void*, unsigned int) { return 0; }

extern "C" bool fn_0215869c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487e40, data_10487e44, data_100304b4, Pointer,
                            data_10487e38, data_10487e3c, data_100304a4, Pointer, data_10485ed4,
                            data_10486d3c, data_10030494, Pointer, data_10485ed0, data_10486d38,
                            data_10030484);

extern "C" bool fn_021586a4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
