#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_021ec78c(void*, const void*);

extern "C" unsigned char data_1004d620[];

extern "C" void* fn_021eca94(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_021ec78c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1004d620;
    return storage;
}

extern "C" void fn_021ec7f0(void* object, unsigned flags);

extern "C" void fn_021ecaf8(void* object, unsigned flags) {
    teardown::destroy<fn_021ec7f0, 0, 0>(object, flags);
}

extern "C" unsigned data_104aadb0;

extern "C" float data_104aadb4;

extern "C" float data_104aadb8;

extern "C" unsigned data_104aadbc;

extern "C" const float data_1004d618;

extern "C" const float data_1004d61c;

extern "C" void fn_021ecbf4() {
    data_104aadb0 = 0;
    data_104aadb4 = data_1004d618;
    data_104aadb8 = data_1004d61c;
    data_104aadbc = 0x8004efu;
}

extern "C" bool fn_021ecc34(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021ecc40(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021ecc4c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021ecc58(void*) { return false; }

extern "C" bool fn_021ecc60(void*) { return false; }

extern "C" bool fn_021ecc68(void* p) { return true; }

extern "C" bool fn_021ecc70(void* p) { return false; }

extern "C" bool fn_021ecc78(void* p) { return false; }

extern "C" bool fn_021ecc80(void*) { return true; }

extern "C" void fn_021ecc88(void*) {}

extern "C" void* fn_021ecc8c(void*, void*) { return 0; }

extern "C" int fn_021ecc94(const void*) { return 0; }

extern "C" bool fn_021ecc9c(void*, void*, void*) { return true; }

extern "C" void* fn_021ecca4(const void*) { return 0; }

extern "C" bool fn_021eccac(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021eccc0(void*) {}

extern "C" void* fn_021eccc4(const void*, unsigned int) { return 0; }

extern "C" bool fn_021ecccc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104888bc, data_104888c0, data_1004d5f8, Pointer,
                            data_104888b4, data_104888b8, data_1004d5e8, Pointer, data_10485ed4,
                            data_10486d3c, data_1004d5d8, Pointer, data_10485ed0, data_10486d38,
                            data_1004d5c8);

extern "C" bool fn_021eccd4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
