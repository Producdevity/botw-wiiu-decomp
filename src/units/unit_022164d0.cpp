#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0222547c(void*, const void*);

extern "C" unsigned char data_10056b48[];

extern "C" void* fn_022163a0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    fn_0222547c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10056b48;
    return storage;
}

extern "C" void fn_022254ec(void* object, unsigned flags);

extern "C" void fn_02216404(void* object, unsigned flags) {
    teardown::destroy<fn_022254ec, 0, 0>(object, flags);
}

extern "C" bool fn_02216524(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02216530(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0221653c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02216548(void*) { return false; }

extern "C" bool fn_02216550(void*) { return false; }

extern "C" bool fn_02216558(void* p) { return true; }

extern "C" bool fn_02216560(void* p) { return false; }

extern "C" bool fn_02216568(void* p) { return false; }

extern "C" bool fn_02216570(void*) { return true; }

extern "C" void fn_02216578(void*) {}

extern "C" void* fn_0221657c(void*, void*) { return 0; }

extern "C" int fn_02216584(const void*) { return 0; }

extern "C" bool fn_0221658c(void*, void*, void*) { return true; }

extern "C" void* fn_02216594(const void*) { return 0; }

extern "C" bool fn_0221659c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022165b0(void*) {}

extern "C" void* fn_022165b4(const void*, unsigned int) { return 0; }

extern "C" bool fn_022165bc(void*, const void*) { return true; }
