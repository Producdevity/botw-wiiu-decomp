#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" bool fn_020c35c8(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_022806ac(void*, const void*);

extern "C" unsigned char data_100173d8[];

extern "C" void* fn_020c35d0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(60);
        if (!storage)
            return storage;
    }
    fn_022806ac(storage, arg);
    *(const void**)((char*)storage + 12) = data_100173d8;
    return storage;
}

extern "C" void fn_02280790(void* object, unsigned flags);

extern "C" void fn_020c3634(void* object, unsigned flags) {
    teardown::destroy<fn_02280790, 0, 0>(object, flags);
}

extern "C" bool fn_020c3a84(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020c3a90(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020c3a9c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020c3aa8(void*) { return false; }

extern "C" bool fn_020c3ab0(void*) { return false; }

extern "C" bool fn_020c3ab8(void* p) { return true; }

extern "C" bool fn_020c3ac0(void* p) { return false; }

extern "C" bool fn_020c3ac8(void* p) { return false; }

extern "C" bool fn_020c3ad0(void*) { return true; }

extern "C" void fn_020c3ad8(void*) {}

extern "C" void* fn_020c3adc(void*, void*) { return 0; }

extern "C" int fn_020c3ae4(const void*) { return 0; }

extern "C" bool fn_020c3aec(void*, void*, void*) { return true; }

extern "C" void* fn_020c3af4(const void*) { return 0; }

extern "C" bool fn_020c3afc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020c3b10(void*) {}

extern "C" void* fn_020c3b14(const void*, unsigned int) { return 0; }

extern "C" bool fn_020c3b1c(void*, const void*) { return true; }
