#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned fn_0217bad4(void* p) { return *(unsigned*)(*(char**)((char*)p + 80) + 0); }

extern "C" unsigned fn_0217bae0(void* p) { return *(unsigned*)(*(char**)((char*)p + 84) + 0); }

extern "C" unsigned fn_0217baec(void* p) { return *(unsigned*)(*(char**)((char*)p + 88) + 0); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_021d0a38(void*, const void*);

extern "C" unsigned char data_10036efc[];

extern "C" void* fn_0217baf8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_021d0a38(storage, a);
    *(const void**)((char*)storage + 12) = data_10036efc;
    *(unsigned char*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_021d0aa8(void* object, unsigned flags);

extern "C" void fn_0217bb64(void* object, unsigned flags) {
    teardown::destroy<fn_021d0aa8, 0, 0>(object, flags);
}

extern "C" unsigned data_104a57c0;

extern "C" float data_104a57c4;

extern "C" float data_104a57c8;

extern "C" unsigned data_104a57cc;

extern "C" const float data_10036ef4;

extern "C" const float data_10036ef8;

extern "C" void fn_0217bd04() {
    data_104a57c0 = 0;
    data_104a57c4 = data_10036ef4;
    data_104a57c8 = data_10036ef8;
    data_104a57cc = 0x8004efu;
}

extern "C" bool fn_0217bd44(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0217bd50(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0217bd5c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0217bd68(void*) { return false; }

extern "C" bool fn_0217bd70(void*) { return false; }

extern "C" bool fn_0217bd78(void* p) { return true; }

extern "C" bool fn_0217bd80(void* p) { return false; }

extern "C" bool fn_0217bd88(void*) { return true; }

extern "C" void fn_0217bd90(void*) {}

extern "C" void* fn_0217bd94(void*, void*) { return 0; }

extern "C" int fn_0217bd9c(const void*) { return 0; }

extern "C" bool fn_0217bda4(void*, void*, void*) { return true; }

extern "C" void* fn_0217bdac(const void*) { return 0; }

extern "C" bool fn_0217bdb4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0217bdc8(void*) {}

extern "C" void* fn_0217bdcc(const void*, unsigned int) { return 0; }

extern "C" bool fn_0217bdd4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104880e8, data_104880ec, data_10036ee4, Pointer,
                            data_104880e0, data_104880e4, data_10036ed4, Pointer, data_104880d8,
                            data_104880dc, data_10036ec4, Token, data_10485ed4, data_10486d3c,
                            data_10036eb4, Token, data_10485ed0, data_10486d38, data_10036ea4);

extern "C" bool fn_0217bddc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
