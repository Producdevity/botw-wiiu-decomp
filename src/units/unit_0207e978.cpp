#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0207a9bc(void*, const void*);

extern "C" unsigned char data_1000e830[];

extern "C" void* fn_0207e574(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(60);
        if (!storage)
            return storage;
    }
    fn_0207a9bc(storage, arg);
    *(const void**)((char*)storage + 12) = data_1000e830;
    return storage;
}

extern "C" void fn_0207aa20(void* object, unsigned flags);

extern "C" void fn_0207e5d8(void* object, unsigned flags) {
    teardown::destroy<fn_0207aa20, 0, 0>(object, flags);
}

extern "C" unsigned data_1049bb04;

extern "C" float data_1049bb08;

extern "C" float data_1049bb0c;

extern "C" unsigned data_1049bb10;

extern "C" const float data_1000e828;

extern "C" const float data_1000e82c;

extern "C" void fn_0207e978() {
    data_1049bb04 = 0;
    data_1049bb08 = data_1000e828;
    data_1049bb0c = data_1000e82c;
    data_1049bb10 = 0x8004efu;
}

extern "C" bool fn_0207e9b8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0207e9c4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0207e9d0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0207e9dc(void*) { return false; }

extern "C" bool fn_0207e9e4(void*) { return false; }

extern "C" bool fn_0207e9ec(void* p) { return true; }

extern "C" bool fn_0207e9f4(void* p) { return false; }

extern "C" bool fn_0207e9fc(void* p) { return false; }

extern "C" bool fn_0207ea04(void*) { return true; }

extern "C" void fn_0207ea0c(void*) {}

extern "C" void* fn_0207ea10(void*, void*) { return 0; }

extern "C" int fn_0207ea18(const void*) { return 0; }

extern "C" bool fn_0207ea20(void*, void*, void*) { return true; }

extern "C" void* fn_0207ea28(const void*) { return 0; }

extern "C" bool fn_0207ea30(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0207ea44(void*) {}

extern "C" void* fn_0207ea48(const void*, unsigned int) { return 0; }

extern "C" bool fn_0207ea50(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10486fcc, data_10486fd0, data_1000e7fc, Pointer,
                            data_10486f44, data_10486f48, data_1000e7ec, Pointer, data_10486f38,
                            data_10486f3c, data_1000e7dc, Token, data_10485ed4, data_10486d3c,
                            data_1000e7cc, Token, data_10485ed0, data_10486d38, data_1000e7bc);

extern "C" bool fn_0207ea58(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
