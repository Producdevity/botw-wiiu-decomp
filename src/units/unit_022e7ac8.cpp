#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02432724(void*, const void*);

extern "C" unsigned char data_1007a278[];

extern "C" void* fn_022e75e8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(128);
        if (!storage)
            return storage;
    }
    fn_02432724(storage, arg);
    *(const void**)((char*)storage + 12) = data_1007a278;
    return storage;
}

extern "C" void fn_024328f0(void* object, unsigned flags);

extern "C" void fn_022e764c(void* object, unsigned flags) {
    teardown::destroy<fn_024328f0, 0, 0>(object, flags);
}

extern "C" bool fn_022e7cf0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022e7cfc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022e7d08(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022e7d14(void*) { return false; }

extern "C" bool fn_022e7d1c(void*) { return false; }

extern "C" bool fn_022e7d24(void* p) { return false; }

extern "C" bool fn_022e7d2c(void* p) { return false; }

extern "C" bool fn_022e7d34(void*) { return true; }

extern "C" void fn_022e7d3c(void*) {}

extern "C" void* fn_022e7d40(void*, void*) { return 0; }

extern "C" int fn_022e7d48(const void*) { return 0; }

extern "C" bool fn_022e7d50(void*, void*, void*) { return true; }

extern "C" void* fn_022e7d58(const void*) { return 0; }

extern "C" bool fn_022e7d60(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022e7d74(void*) {}

extern "C" void* fn_022e7d78(const void*, unsigned int) { return 0; }

extern "C" bool fn_022e7d80(void*, const void*) { return true; }

extern "C" unsigned fn_022e7d8c(void* p) { return *(unsigned*)((char*)p + 124); }
