#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02118d3c(void*, const void*);

extern "C" unsigned char data_100261f0[];

extern "C" void* fn_02119228(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(140);
        if (!storage)
            return storage;
    }
    fn_02118d3c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100261f0;
    return storage;
}

extern "C" unsigned data_1049fb94;

extern "C" float data_1049fb98;

extern "C" float data_1049fb9c;

extern "C" unsigned data_1049fba0;

extern "C" const float data_100261e8;

extern "C" const float data_100261ec;

extern "C" void fn_021192ac() {
    data_1049fb94 = 0;
    data_1049fb98 = data_100261e8;
    data_1049fb9c = data_100261ec;
    data_1049fba0 = 0x8004efu;
}

extern "C" bool fn_021192ec(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021192f8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02119304(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02119310(void* p) { return false; }

extern "C" bool fn_02119318(void* p) { return false; }

extern "C" bool fn_02119320(void* p) { return true; }

extern "C" bool fn_02119328(void* p) { return true; }

extern "C" bool fn_02119330(void* p) { return false; }

extern "C" bool fn_02119338(void* p) { return false; }

extern "C" bool fn_02119340(void* p) { return true; }

extern "C" void* fn_0211934c(void*, void*) { return 0; }

extern "C" int fn_02119354(const void*) { return 0; }

extern "C" bool fn_0211935c(void* p) { return true; }

extern "C" void* fn_02119364(const void*) { return 0; }

extern "C" bool fn_0211936c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02119380(void*) {}

extern "C" void* fn_02119384(const void*, unsigned int) { return 0; }

extern "C" bool fn_0211938c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10487a38, data_10487a3c, data_100261cc, Pointer,
                            data_10487a28, data_10487a2c, data_100261bc, Pointer, data_10487130,
                            data_10487158, data_100261ac, Token, data_10485ed4, data_10486d3c,
                            data_1002619c, Token, data_10485ed0, data_10486d38, data_1002618c);

extern "C" bool fn_02119394(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
