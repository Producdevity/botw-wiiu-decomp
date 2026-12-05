#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_020ddeb0(void* p) { *((unsigned char*)p + 44) = 0; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_03280f5c(void*, const void*);

extern "C" unsigned char data_1001be98[];

extern "C" unsigned char data_1001bfb0[];

extern "C" void* fn_020ddf34(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(48);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_03280f5c(storage, a);
    *(const void**)((char*)storage + 12) = data_1001be98;
    *(const void**)((char*)storage + 24) = data_1001bfb0;
    *(unsigned char*)((char*)storage + 44) = 0;
    return storage;
}

extern "C" unsigned data_1049e59c;

extern "C" float data_1049e5a0;

extern "C" float data_1049e5a4;

extern "C" unsigned data_1049e5a8;

extern "C" const float data_1001be90;

extern "C" const float data_1001be94;

extern "C" void fn_020ddfac() {
    data_1049e59c = 0;
    data_1049e5a0 = data_1001be90;
    data_1049e5a4 = data_1001be94;
    data_1049e5a8 = 0x8004efu;
}

extern "C" bool fn_020de06c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020de078(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020de084(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020de090(void*) { return false; }

extern "C" bool fn_020de098(void*) { return false; }

extern "C" bool fn_020de0a0(void* p) { return true; }

extern "C" bool fn_020de0a8(void*, void*) { return true; }

extern "C" void fn_020de0b0(void*) {}

extern "C" bool fn_020de0b8(void* p) { return false; }

extern "C" bool fn_020de0c0(void*) { return true; }

extern "C" void fn_020de0c8(void*) {}

extern "C" void* fn_020de0cc(void*, void*) { return 0; }

extern "C" int fn_020de0d4(const void*) { return 0; }

extern "C" bool fn_020de0dc(void*, void*, void*) { return true; }

extern "C" void* fn_020de0e4(const void*) { return 0; }

extern "C" bool fn_020de0ec(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020de100(void*) {}

extern "C" void* fn_020de104(const void*, unsigned int) { return 0; }

extern "C" bool fn_020de10c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048764c, data_10487650, data_1001be80, Pointer,
                            data_10487644, data_10487648, data_1001be70, Pointer, data_10485ed4,
                            data_10486d3c, data_1001be60, Pointer, data_10485ed0, data_10486d38,
                            data_1001be50);

extern "C" bool fn_020de13c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
