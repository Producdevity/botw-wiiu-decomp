#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02117438(void*, const void*);

extern "C" unsigned char data_10025b78[];

extern "C" void* fn_0211819c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(164);
        if (!storage)
            return storage;
    }
    fn_02117438(storage, arg);
    *(const void**)((char*)storage + 12) = data_10025b78;
    return storage;
}

extern "C" void fn_021174c8(void* object, unsigned flags);

extern "C" void fn_02118200(void* object, unsigned flags) {
    teardown::destroy<fn_021174c8, 0, 0>(object, flags);
}

extern "C" unsigned data_1049fb30;

extern "C" float data_1049fb34;

extern "C" float data_1049fb38;

extern "C" unsigned data_1049fb3c;

extern "C" const float data_10025b70;

extern "C" const float data_10025b74;

extern "C" void fn_021182f0() {
    data_1049fb30 = 0;
    data_1049fb34 = data_10025b70;
    data_1049fb38 = data_10025b74;
    data_1049fb3c = 0x8004efu;
}

extern "C" bool fn_02118330(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0211833c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02118348(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02118354(void*) { return false; }

extern "C" bool fn_0211835c(void*) { return false; }

extern "C" bool fn_02118364(void* p) { return true; }

extern "C" bool fn_0211836c(void* p) { return false; }

extern "C" bool fn_02118374(void*) { return true; }

extern "C" void fn_0211837c(void*) {}

extern "C" void* fn_02118380(void*, void*) { return 0; }

extern "C" int fn_02118388(const void*) { return 0; }

extern "C" bool fn_02118390(void*, void*, void*) { return true; }

extern "C" void* fn_02118398(const void*) { return 0; }

extern "C" bool fn_021183a0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021183b4(void*) {}

extern "C" void* fn_021183b8(const void*, unsigned int) { return 0; }

extern "C" bool fn_021183c0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10487a08, data_10487a0c, data_10025b60, Pointer,
                            data_10487a00, data_10487a04, data_10025b50, Pointer, data_104879f8,
                            data_104879fc, data_10025b40, Token, data_10485ed4, data_10486d3c,
                            data_10025b30, Token, data_10485ed0, data_10486d38, data_10025b20);

extern "C" bool fn_021183cc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
