#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_021ec78c(void*, const void*);

extern "C" unsigned char data_1004d788[];

extern "C" void* fn_021ecdd0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_021ec78c(storage, a);
    *(const void**)((char*)storage + 12) = data_1004d788;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_021ec7f0(void* object, unsigned flags);

extern "C" void fn_021ece3c(void* object, unsigned flags) {
    teardown::destroy<fn_021ec7f0, 0, 0>(object, flags);
}

extern "C" bool fn_021ed148(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021ed154(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021ed160(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021ed16c(void*) { return false; }

extern "C" bool fn_021ed174(void*) { return false; }

extern "C" bool fn_021ed17c(void* p) { return true; }

extern "C" bool fn_021ed184(void* p) { return false; }

extern "C" bool fn_021ed18c(void* p) { return false; }

extern "C" bool fn_021ed194(void*) { return true; }

extern "C" void fn_021ed19c(void*) {}

extern "C" void* fn_021ed1a0(void*, void*) { return 0; }

extern "C" int fn_021ed1a8(const void*) { return 0; }

extern "C" bool fn_021ed1b0(void*, void*, void*) { return true; }

extern "C" void* fn_021ed1b8(const void*) { return 0; }

extern "C" bool fn_021ed1c0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021ed1d4(void*) {}

extern "C" void* fn_021ed1d8(const void*, unsigned int) { return 0; }

extern "C" bool fn_021ed1e0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104888c4, data_104888c8, data_1004d758, Pointer,
                            data_104888b4, data_104888b8, data_1004d748, Pointer, data_10485ed4,
                            data_10486d3c, data_1004d738, Pointer, data_10485ed0, data_10486d38,
                            data_1004d728);

extern "C" bool fn_021ed1e8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
