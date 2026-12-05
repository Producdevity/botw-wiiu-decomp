#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_022ba980(void*, const void*);

extern "C" unsigned char data_1007aef0[];

extern "C" const float data_1007aed0;

extern "C" void* fn_022ecc9c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(108);
        if (!storage)
            return storage;
    }
    fn_022ba980(storage, arg);
    *(const void**)((char*)storage + 12) = data_1007aef0;
    *(float*)((char*)storage + 104) = data_1007aed0;
    return storage;
}

extern "C" bool fn_022ecd9c(void* p) { return true; }

extern "C" bool fn_022ed330(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022ed33c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022ed348(void* p) { return false; }

extern "C" bool fn_022ed350(void* p) { return false; }

extern "C" bool fn_022ed358(void* p) { return true; }

extern "C" bool fn_022ed360(void* p) { return false; }

extern "C" bool fn_022ed368(void* p) { return false; }

extern "C" bool fn_022ed370(void* p) { return true; }

extern "C" void* fn_022ed37c(void*, void*) { return 0; }

extern "C" int fn_022ed384(const void*) { return 0; }

extern "C" bool fn_022ed38c(void* p) { return true; }

extern "C" void* fn_022ed394(const void*) { return 0; }

extern "C" bool fn_022ed39c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022ed3b0(void*) {}

extern "C" void* fn_022ed3b4(const void*, unsigned int) { return 0; }

extern "C" bool fn_022ed3bc(void*, const void*) { return true; }

extern "C" bool fn_022ed3c4(const unsigned char*) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104899f4, data_104899f8, data_1007ae80, Pointer,
                            data_104897e0, data_104897dc, data_1007ae70, Pointer, data_10485ed4,
                            data_10486d3c, data_1007ae38, Pointer, data_10485ed0, data_10486d38,
                            data_1007ae28);

extern "C" bool fn_022ed3cc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
