#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_021d53ac(void*, const void*);

extern "C" unsigned char data_10047c6c[];

extern "C" void* fn_021d774c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(148);
        if (!storage)
            return storage;
    }
    fn_021d53ac(storage, arg);
    *(const void**)((char*)storage + 12) = data_10047c6c;
    return storage;
}

extern "C" bool fn_021d77c4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021d77d0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021d77dc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021d77e8(void*) { return false; }

extern "C" bool fn_021d77f0(void*) { return false; }

extern "C" bool fn_021d77f8(void* p) { return true; }

extern "C" bool fn_021d7800(void* p) { return false; }

extern "C" bool fn_021d7808(void* p) { return false; }

extern "C" bool fn_021d7810(void*) { return true; }

extern "C" void fn_021d7818(void*) {}

extern "C" void* fn_021d781c(void*, void*) { return 0; }

extern "C" int fn_021d7824(const void*) { return 0; }

extern "C" bool fn_021d782c(void*, void*, void*) { return true; }

extern "C" void* fn_021d7834(const void*) { return 0; }

extern "C" bool fn_021d783c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021d7850(void*) {}

extern "C" void* fn_021d7854(const void*, unsigned int) { return 0; }

extern "C" bool fn_021d785c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104886ac, data_104886b0, data_10047c5c, Pointer,
                            data_10488688, data_10488684, data_10047c4c, Pointer, data_10488680,
                            data_1048867c, data_10047c3c, Token, data_10485ed4, data_10486d3c,
                            data_10047c2c, Token, data_10485ed0, data_10486d38, data_10047c1c);

extern "C" bool fn_021d786c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_021d54c0(void* object, unsigned flags);

extern "C" void fn_021d79ac(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_021d54c0, 0, 0>(object, release_flags);
}

extern "C" unsigned char data_10047dfc[];

extern "C" void* fn_021d7a00(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(148);
        if (!storage)
            return storage;
    }
    fn_021d53ac(storage, arg);
    *(const void**)((char*)storage + 12) = data_10047dfc;
    return storage;
}

extern "C" bool fn_021d7afc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021d7b08(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021d7b14(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021d7b20(void*) { return false; }

extern "C" bool fn_021d7b28(void*) { return false; }

extern "C" bool fn_021d7b30(void* p) { return true; }

extern "C" bool fn_021d7b38(void* p) { return false; }

extern "C" bool fn_021d7b40(void* p) { return false; }

extern "C" bool fn_021d7b48(void*) { return true; }

extern "C" void fn_021d7b50(void*) {}

extern "C" void* fn_021d7b54(void*, void*) { return 0; }

extern "C" int fn_021d7b5c(const void*) { return 0; }

extern "C" bool fn_021d7b64(void*, void*, void*) { return true; }

extern "C" void* fn_021d7b6c(const void*) { return 0; }

extern "C" bool fn_021d7b74(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021d7b88(void*) {}

extern "C" void* fn_021d7b8c(const void*, unsigned int) { return 0; }

extern "C" bool fn_021d7b94(void*, const void*) { return true; }
