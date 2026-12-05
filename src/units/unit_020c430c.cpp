#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" float fn_020c4074(void* p) { return *(float*)(*(char**)((char*)p + 104) + 0); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02283a0c(void*, const void*);

extern "C" unsigned char data_100176f0[];

extern "C" void* fn_020c4080(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(60);
        if (!storage)
            return storage;
    }
    fn_02283a0c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100176f0;
    return storage;
}

extern "C" void fn_02283af0(void* object, unsigned flags);

extern "C" void fn_020c40e4(void* object, unsigned flags) {
    teardown::destroy<fn_02283af0, 0, 0>(object, flags);
}

extern "C" bool fn_020c4534(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020c4540(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020c454c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020c4558(void*) { return false; }

extern "C" bool fn_020c4560(void*) { return false; }

extern "C" bool fn_020c4568(void* p) { return true; }

extern "C" bool fn_020c4570(void* p) { return false; }

extern "C" bool fn_020c4578(void* p) { return false; }

extern "C" bool fn_020c4580(void*) { return true; }

extern "C" void fn_020c4588(void*) {}

extern "C" void* fn_020c458c(void*, void*) { return 0; }

extern "C" int fn_020c4594(const void*) { return 0; }

extern "C" bool fn_020c459c(void*, void*, void*) { return true; }

extern "C" void* fn_020c45a4(const void*) { return 0; }

extern "C" bool fn_020c45ac(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020c45c0(void*) {}

extern "C" void* fn_020c45c4(const void*, unsigned int) { return 0; }

extern "C" bool fn_020c45cc(void*, const void*) { return true; }
