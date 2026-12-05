#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_03261350(void*, const void*);

extern "C" unsigned char data_1002740c[];

extern "C" void* fn_02121e24(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(140);
        if (!storage)
            return storage;
    }
    fn_03261350(storage, arg);
    *(const void**)((char*)storage + 12) = data_1002740c;
    return storage;
}

extern "C" bool fn_02122340(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0212234c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02122358(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02122364(void*) { return false; }

extern "C" bool fn_0212236c(void*) { return false; }

extern "C" bool fn_02122374(void* p) { return true; }

extern "C" bool fn_0212237c(void*, void*) { return true; }

extern "C" bool fn_02122384(void* p) { return false; }

extern "C" bool fn_0212238c(void* p) { return false; }

extern "C" bool fn_02122394(void*) { return true; }

extern "C" void fn_0212239c(void*) {}

extern "C" void* fn_021223a0(void*, void*) { return 0; }

extern "C" int fn_021223a8(const void*) { return 0; }

extern "C" bool fn_021223b0(void*, void*, void*) { return true; }

extern "C" void* fn_021223b8(const void*) { return 0; }

extern "C" bool fn_021223c0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021223d4(void*) {}

extern "C" void* fn_021223d8(const void*, unsigned int) { return 0; }

extern "C" bool fn_021223e0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487a90, data_10487a94, data_100273bc, Pointer,
                            data_104879f8, data_104879fc, data_100273ac, Pointer, data_10485ed4,
                            data_10486d3c, data_1002738c, Pointer, data_10485ed0, data_10486d38,
                            data_1002737c);

extern "C" bool fn_021223e8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
