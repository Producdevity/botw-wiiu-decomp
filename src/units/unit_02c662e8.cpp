#include "botw/virtual_callback_forwarding.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c8cc68(void*, const void*);

extern "C" unsigned char data_101c9260[];

extern "C" void* fn_02c65fb0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_02c8cc68(storage, arg);
    *(const void**)((char*)storage + 12) = data_101c9260;
    return storage;
}

extern "C" bool fn_02c66510(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02c6651c(void*) { return false; }

extern "C" bool fn_02c66524(void*) { return false; }

extern "C" bool fn_02c6652c(void* p) { return true; }

extern "C" bool fn_02c66534(void*, void*) { return true; }

extern "C" bool fn_02c6653c(void* p) { return false; }

extern "C" bool fn_02c66544(void* p) { return false; }

extern "C" bool fn_02c6654c(void*) { return true; }

extern "C" void fn_02c66554(void*) {}

extern "C" void* fn_02c66558(void*, void*) { return 0; }

extern "C" int fn_02c66560(const void*) { return 0; }

extern "C" bool fn_02c66568(void*, void*, void*) { return true; }

extern "C" void* fn_02c66570(const void*) { return 0; }

extern "C" bool fn_02c66578(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c6658c(void*) {}

extern "C" void* fn_02c66590(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c66598(void*, const void*) { return true; }
