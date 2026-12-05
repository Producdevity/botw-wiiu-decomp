#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02163a88(void*, const void*);

extern "C" unsigned char data_1003dd50[];

extern "C" void* fn_021a36ac(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(44);
        if (!storage)
            return storage;
    }
    fn_02163a88(storage, arg);
    *(const void**)((char*)storage + 12) = data_1003dd50;
    *(unsigned*)((char*)storage + 28) = 0;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    *(unsigned*)((char*)storage + 40) = 0;
    return storage;
}

extern "C" void fn_02163b24(void* object, unsigned flags);

extern "C" void fn_021a3724(void* object, unsigned flags) {
    teardown::destroy<fn_02163b24, 0, 0>(object, flags);
}

extern "C" unsigned data_104a8008;

extern "C" float data_104a800c;

extern "C" float data_104a8010;

extern "C" unsigned data_104a8014;

extern "C" const float data_1003dd48;

extern "C" const float data_1003dd4c;

extern "C" void fn_021a3ad8() {
    data_104a8008 = 0;
    data_104a800c = data_1003dd48;
    data_104a8010 = data_1003dd4c;
    data_104a8014 = 0x8004efu;
}

extern "C" bool fn_021a3b18(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_021a3b5c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021a3b68(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021a3b74(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021a3b80(void*) { return false; }

extern "C" bool fn_021a3b88(void*) { return false; }

extern "C" bool fn_021a3b90(void* p) { return true; }

extern "C" bool fn_021a3b98(void* p) { return false; }

extern "C" bool fn_021a3ba0(void* p) { return false; }

extern "C" bool fn_021a3ba8(void*) { return true; }

extern "C" void fn_021a3bb0(void*) {}

extern "C" void* fn_021a3bb4(void*, void*) { return 0; }

extern "C" int fn_021a3bbc(const void*) { return 0; }

extern "C" bool fn_021a3bc4(void*, void*, void*) { return true; }

extern "C" void* fn_021a3bcc(const void*) { return 0; }

extern "C" bool fn_021a3bd4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021a3be8(void*) {}

extern "C" void* fn_021a3bec(const void*, unsigned int) { return 0; }

extern "C" bool fn_021a3d84(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488370, data_10488374, data_1003dcfc, Pointer,
                            data_10487f30, data_10487f34, data_1003dcec, Pointer, data_10485ed4,
                            data_10486d3c, data_1003dcdc, Pointer, data_10485ed0, data_10486d38,
                            data_1003dccc);

extern "C" bool fn_021a3d8c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
