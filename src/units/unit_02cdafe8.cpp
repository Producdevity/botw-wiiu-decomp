#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cdabe0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02cdac34(void* p) { return *((unsigned char*)p + 16); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101d92ac[];

extern "C" void* fn_02cdac3c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02c6430c(storage, a);
    *(const void**)((char*)storage + 12) = data_101d92ac;
    *(unsigned char*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" bool fn_02cdb210(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cdb21c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cdb228(void*) { return false; }

extern "C" bool fn_02cdb230(void*) { return false; }

extern "C" bool fn_02cdb238(void* p) { return true; }

extern "C" bool fn_02cdb240(void*, void*) { return true; }

extern "C" bool fn_02cdb24c(void* p) { return false; }

extern "C" bool fn_02cdb254(void*) { return true; }

extern "C" void fn_02cdb25c(void*) {}

extern "C" void* fn_02cdb260(void*, void*) { return 0; }

extern "C" int fn_02cdb268(const void*) { return 0; }

extern "C" bool fn_02cdb270(void*, void*, void*) { return true; }

extern "C" void* fn_02cdb278(const void*) { return 0; }

extern "C" bool fn_02cdb280(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cdb294(void*) {}

extern "C" void* fn_02cdb298(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cdb2a0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1049003c, data_104910d8, data_101d9244, Pointer,
                            data_1048999c, data_104899a0, data_101d9234, Pointer, data_10487130,
                            data_10487158, data_101d9224, Token, data_10485ed4, data_10486d3c,
                            data_101d9214, Token, data_10485ed0, data_10486d38, data_101d9204);

extern "C" bool fn_02cdb2a8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
