#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_022578e0(void*, const void*);

extern "C" unsigned char data_10063624[];

extern "C" void* fn_02258094(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(56);
        if (!storage)
            return storage;
    }
    fn_022578e0(storage, arg);
    *(const void**)((char*)storage + 12) = data_10063624;
    return storage;
}

extern "C" void fn_022579d0(void* object, unsigned flags);

extern "C" void fn_022580f8(void* object, unsigned flags) {
    teardown::destroy<fn_022579d0, 0, 0>(object, flags);
}

extern "C" bool fn_02258434(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02258440(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0225844c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02258458(void*) { return false; }

extern "C" bool fn_02258460(void*) { return false; }

extern "C" bool fn_02258468(void* p) { return true; }

extern "C" bool fn_02258470(void* p) { return false; }

extern "C" bool fn_02258478(void* p) { return false; }

extern "C" bool fn_02258480(void*) { return true; }

extern "C" void fn_02258488(void*) {}

extern "C" void* fn_0225848c(void*, void*) { return 0; }

extern "C" int fn_02258494(const void*) { return 0; }

extern "C" bool fn_0225849c(void*, void*, void*) { return true; }

extern "C" void* fn_022584a4(const void*) { return 0; }

extern "C" bool fn_022584ac(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022584c0(void*) {}

extern "C" void* fn_022584c4(const void*, unsigned int) { return 0; }

extern "C" bool fn_022584cc(void*, const void*) { return true; }
