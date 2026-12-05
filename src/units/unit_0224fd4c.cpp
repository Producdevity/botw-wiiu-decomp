#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0241a620(void*, const void*);

extern "C" unsigned char data_10061a6c[];

extern "C" void* fn_0224fab0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    fn_0241a620(storage, arg);
    *(const void**)((char*)storage + 12) = data_10061a6c;
    return storage;
}

extern "C" void fn_0241a68c(void* object, unsigned flags);

extern "C" void fn_0224fb14(void* object, unsigned flags) {
    teardown::destroy<fn_0241a68c, 0, 0>(object, flags);
}

extern "C" bool fn_0224ff74(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0224ff80(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0224ff8c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0224ff98(void*) { return false; }

extern "C" bool fn_0224ffa0(void*) { return false; }

extern "C" bool fn_0224ffa8(void* p) { return true; }

extern "C" bool fn_0224ffb0(void* p) { return false; }

extern "C" bool fn_0224ffb8(void* p) { return false; }

extern "C" bool fn_0224ffc0(void*) { return true; }

extern "C" void fn_0224ffc8(void*) {}

extern "C" void* fn_0224ffcc(void*, void*) { return 0; }

extern "C" int fn_0224ffd4(const void*) { return 0; }

extern "C" bool fn_0224ffdc(void*, void*, void*) { return true; }

extern "C" void* fn_0224ffe4(const void*) { return 0; }

extern "C" bool fn_0224ffec(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02250000(void*) {}

extern "C" void* fn_02250004(const void*, unsigned int) { return 0; }

extern "C" bool fn_0225000c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048901c, data_10489020, data_100619f8, Pointer,
                            data_10489014, data_10489018, data_100619e8, Pointer, data_1048900c,
                            data_10489010, data_100619d8, Token, data_10485ed4, data_10486d3c,
                            data_100619c8, Token, data_10485ed0, data_10486d38, data_100619b8);

extern "C" bool fn_02250014(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
