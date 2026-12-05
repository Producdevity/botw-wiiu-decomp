#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_022d1ae0(void*, const void*);

extern "C" unsigned char data_100a1324[];

extern "C" void* fn_023c33ac(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(168);
        if (!storage)
            return storage;
    }
    fn_022d1ae0(storage, arg);
    *(const void**)((char*)storage + 12) = data_100a1324;
    return storage;
}

extern "C" void fn_022d1bc0(void* object, unsigned flags);

extern "C" void fn_023c3410(void* object, unsigned flags) {
    teardown::destroy<fn_022d1bc0, 0, 0>(object, flags);
}

extern "C" bool fn_023c3788(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023c3794(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023c37a0(void*) { return false; }

extern "C" bool fn_023c37a8(void*) { return false; }

extern "C" bool fn_023c37b0(void* p) { return true; }

extern "C" bool fn_023c37b8(void* p) { return false; }

extern "C" bool fn_023c37c0(void* p) { return false; }

extern "C" bool fn_023c37c8(void*) { return true; }

extern "C" void fn_023c37d0(void*) {}

extern "C" void* fn_023c37d4(void*, void*) { return 0; }

extern "C" int fn_023c37dc(const void*) { return 0; }

extern "C" bool fn_023c37e4(void*, void*, void*) { return true; }

extern "C" void* fn_023c37ec(const void*) { return 0; }

extern "C" bool fn_023c37f4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023c3808(void*) {}

extern "C" void* fn_023c380c(const void*, unsigned int) { return 0; }

extern "C" bool fn_023c3814(void*, const void*) { return true; }

extern "C" bool fn_023c381c(const unsigned char*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048a6f4, data_1048a6f8, data_100a1290, Pointer,
                            data_104898e0, data_104898dc, data_100a1280, Pointer, data_104898d4,
                            data_104898d8, data_100a1270, Token, data_10485ed4, data_10486d3c,
                            data_100a1260, Token, data_10485ed0, data_10486d38, data_100a1250);

extern "C" bool fn_023c3824(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
