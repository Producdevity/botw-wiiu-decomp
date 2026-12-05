#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02266c2c(void*, const void*);

extern "C" unsigned char data_1009f540[];

extern "C" void* fn_023b918c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    fn_02266c2c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1009f540;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023b91f0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023b9404(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023b9410(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023b941c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023b9428(void* p) { return false; }

extern "C" bool fn_023b9430(void* p) { return false; }

extern "C" bool fn_023b9438(void* p) { return true; }

extern "C" bool fn_023b9440(void* p) { return false; }

extern "C" bool fn_023b9448(void* p) { return false; }

extern "C" bool fn_023b9450(void* p) { return true; }

extern "C" void* fn_023b945c(void*, void*) { return 0; }

extern "C" int fn_023b9464(const void*) { return 0; }

extern "C" bool fn_023b946c(void* p) { return true; }

extern "C" void* fn_023b9474(const void*) { return 0; }

extern "C" bool fn_023b947c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023b9490(void*) {}

extern "C" void* fn_023b9494(const void*, unsigned int) { return 0; }

extern "C" bool fn_023b949c(void*, const void*) { return true; }
