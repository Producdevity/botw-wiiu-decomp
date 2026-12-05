#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02231908(void*, const void*);

extern "C" unsigned char data_1007c6a4[];

extern "C" void* fn_022f6e3c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(64);
        if (!storage)
            return storage;
    }
    fn_02231908(storage, arg);
    *(const void**)((char*)storage + 12) = data_1007c6a4;
    return storage;
}

extern "C" void fn_022319d8(void* object, unsigned flags);

extern "C" void fn_022f6ea0(void* object, unsigned flags) {
    teardown::destroy<fn_022319d8, 0, 0>(object, flags);
}

extern "C" void fn_02231d20(void*);

extern "C" int fn_022f6ef4(void*);

extern "C" void fn_022f6f90(void*);

extern "C" void fn_022f6fc0(void* object) {
    fn_02231d20(object);
    if (fn_022f6ef4(object) != 0) {
        fn_022f6f90(object);
    }
}

extern "C" bool fn_022f7328(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022f7334(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022f7340(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022f734c(void*) { return false; }

extern "C" bool fn_022f7354(void*) { return false; }

extern "C" bool fn_022f735c(void* p) { return true; }

extern "C" bool fn_022f7364(void* p) { return false; }

extern "C" bool fn_022f736c(void* p) { return false; }

extern "C" bool fn_022f7374(void*) { return true; }

extern "C" void fn_022f737c(void*) {}

extern "C" void* fn_022f7380(void*, void*) { return 0; }

extern "C" int fn_022f7388(const void*) { return 0; }

extern "C" bool fn_022f7390(void*, void*, void*) { return true; }

extern "C" void* fn_022f7398(const void*) { return 0; }

extern "C" bool fn_022f73a0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022f73b4(void*) {}

extern "C" void* fn_022f73b8(const void*, unsigned int) { return 0; }

extern "C" bool fn_022f73c0(void*, const void*) { return true; }
