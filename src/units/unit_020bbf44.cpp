#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" float fn_020bbe6c(void* p) { return *(float*)(*(char**)((char*)p + 16) + 0); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0230b9f8(void*, const void*);

extern "C" unsigned char data_10015cc4[];

extern "C" void* fn_020bbe78(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(80);
        if (!storage)
            return storage;
    }
    fn_0230b9f8(storage, arg);
    *(const void**)((char*)storage + 12) = data_10015cc4;
    return storage;
}

extern "C" void fn_0230ba64(void* object, unsigned flags);

extern "C" void fn_020bbedc(void* object, unsigned flags) {
    teardown::destroy<fn_0230ba64, 0, 0>(object, flags);
}

extern "C" unsigned data_1049d218;

extern "C" float data_1049d21c;

extern "C" float data_1049d220;

extern "C" unsigned data_1049d224;

extern "C" const float data_10015cbc;

extern "C" const float data_10015cc0;

extern "C" void fn_020bbf44() {
    data_1049d218 = 0;
    data_1049d21c = data_10015cbc;
    data_1049d220 = data_10015cc0;
    data_1049d224 = 0x8004efu;
}

extern "C" bool fn_020bbf84(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020bbf90(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020bbf9c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020bbfa8(void*) { return false; }

extern "C" bool fn_020bbfb0(void*) { return false; }

extern "C" bool fn_020bbfb8(void* p) { return true; }

extern "C" bool fn_020bbfc0(void* p) { return false; }

extern "C" bool fn_020bbfc8(void* p) { return false; }

extern "C" bool fn_020bbfd0(void*) { return true; }

extern "C" void fn_020bbfd8(void*) {}

extern "C" void* fn_020bbfdc(void*, void*) { return 0; }

extern "C" int fn_020bbfe4(const void*) { return 0; }

extern "C" bool fn_020bbfec(void*, void*, void*) { return true; }

extern "C" void* fn_020bbff4(const void*) { return 0; }

extern "C" bool fn_020bbffc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020bc010(void*) {}

extern "C" void* fn_020bc014(const void*, unsigned int) { return 0; }

extern "C" bool fn_020bc01c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104872fc, data_10487300, data_10015cac, Pointer,
                            data_104872f4, data_104872f8, data_10015c9c, Pointer, data_10486f4c,
                            data_10486f50, data_10015c8c, Token, data_10485ed4, data_10486d3c,
                            data_10015c7c, Token, data_10485ed0, data_10486d38, data_10015c6c);

extern "C" bool fn_020bc024(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
