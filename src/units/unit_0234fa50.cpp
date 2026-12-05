#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_1008c7ec;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0234fe1c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0234f7c8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(80);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0234fe1c(storage, a);
    *(const void**)((char*)storage + 12) = &data_1008c7ec;
    void* member = (char*)storage + 72;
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

extern "C" void fn_0234ff10(void* object, unsigned flags);

extern "C" void fn_0234f85c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0234ff10, 0, 0>(object, release_flags);
}

extern "C" unsigned data_104bad0c;

extern "C" float data_104bad10;

extern "C" float data_104bad14;

extern "C" unsigned data_104bad18;

extern "C" const float data_1008c7e4;

extern "C" const float data_1008c7e8;

extern "C" void fn_0234fa50() {
    data_104bad0c = 0;
    data_104bad10 = data_1008c7e4;
    data_104bad14 = data_1008c7e8;
    data_104bad18 = 0x8004efu;
}

extern "C" bool fn_0234fa90(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0234fa9c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0234faa8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0234fab4(void* p) { return false; }

extern "C" bool fn_0234fabc(void* p) { return false; }

extern "C" bool fn_0234fac4(void* p) { return true; }

extern "C" bool fn_0234facc(void* p) { return false; }

extern "C" bool fn_0234fad4(void* p) { return false; }

extern "C" bool fn_0234fadc(void* p) { return true; }

extern "C" void* fn_0234fae8(void*, void*) { return 0; }

extern "C" int fn_0234faf0(const void*) { return 0; }

extern "C" bool fn_0234faf8(void* p) { return true; }

extern "C" void* fn_0234fb00(const void*) { return 0; }

extern "C" bool fn_0234fb08(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0234fb1c(void*) {}

extern "C" void* fn_0234fb20(const void*, unsigned int) { return 0; }

extern "C" bool fn_0234fcd8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a024, data_1048a028, data_1008c7c8, Pointer,
                            data_1048a01c, data_1048a020, data_1008c7b8, Pointer, data_10485ed4,
                            data_10486d3c, data_1008c7a8, Pointer, data_10485ed0, data_10486d38,
                            data_1008c798);

extern "C" bool fn_0234fce0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
