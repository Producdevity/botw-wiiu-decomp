#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_021e4194(void*, const void*);

extern "C" unsigned char data_1004b170[];

extern "C" void* fn_021e3ab0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(92);
        if (!storage)
            return storage;
    }
    fn_021e4194(storage, arg);
    *(const void**)((char*)storage + 12) = data_1004b170;
    return storage;
}

extern "C" void fn_021e4268(void* object, unsigned flags);

extern "C" void fn_021e3b14(void* object, unsigned flags) {
    teardown::destroy<fn_021e4268, 0, 0>(object, flags);
}

extern "C" unsigned data_104aab40;

extern "C" float data_104aab44;

extern "C" float data_104aab48;

extern "C" unsigned data_104aab4c;

extern "C" const float data_1004b168;

extern "C" const float data_1004b16c;

extern "C" void fn_021e3d10() {
    data_104aab40 = 0;
    data_104aab44 = data_1004b168;
    data_104aab48 = data_1004b16c;
    data_104aab4c = 0x8004efu;
}

extern "C" bool fn_021e3d50(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021e3d5c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021e3d68(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021e3d74(void*) { return false; }

extern "C" bool fn_021e3d7c(void*) { return false; }

extern "C" bool fn_021e3d84(void* p) { return true; }

extern "C" bool fn_021e3d8c(void* p) { return false; }

extern "C" bool fn_021e3d94(void* p) { return false; }

extern "C" bool fn_021e3d9c(void*) { return true; }

extern "C" void fn_021e3da4(void*) {}

extern "C" void* fn_021e3da8(void*, void*) { return 0; }

extern "C" int fn_021e3db0(const void*) { return 0; }

extern "C" bool fn_021e3db8(void*, void*, void*) { return true; }

extern "C" void* fn_021e3dc0(const void*) { return 0; }

extern "C" bool fn_021e3dc8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021e3ddc(void*) {}

extern "C" void* fn_021e3de0(const void*, unsigned int) { return 0; }

extern "C" bool fn_021e3de8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104887f0, data_104887ec, data_1004b148, Pointer,
                            data_104887e8, data_104887e4, data_1004b138, Pointer, data_10485ed4,
                            data_10486d3c, data_1004b128, Pointer, data_10485ed0, data_10486d38,
                            data_1004b118);

extern "C" bool fn_021e3df0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
