#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0221d928(void*, const void*);

extern "C" unsigned char data_10051f94[];

extern "C" void* fn_02202a44(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    fn_0221d928(storage, arg);
    *(const void**)((char*)storage + 12) = data_10051f94;
    return storage;
}

extern "C" void fn_0221d998(void* object, unsigned flags);

extern "C" void fn_02202aa8(void* object, unsigned flags) {
    teardown::destroy<fn_0221d998, 0, 0>(object, flags);
}

extern "C" void fn_0221da14(void*);

extern "C" void fn_0221da90(void*);

extern "C" void fn_02202b04(char* self) {
    fn_0221da14(self);
    char* vtable = *(char**)(*(char**)(self + 0xC) + 0x104);
    typedef int (*Method)(void*);
    if (((Method)vtable)(self) != 0) {
        fn_0221da90(self);
    }
}

extern "C" unsigned data_104ac370;

extern "C" float data_104ac374;

extern "C" float data_104ac378;

extern "C" unsigned data_104ac37c;

extern "C" const float data_10051f8c;

extern "C" const float data_10051f90;

extern "C" void fn_02202b5c() {
    data_104ac370 = 0;
    data_104ac374 = data_10051f8c;
    data_104ac378 = data_10051f90;
    data_104ac37c = 0x8004efu;
}

extern "C" bool fn_02202b9c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02202ba8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02202bb4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02202bc0(void* p) { return false; }

extern "C" bool fn_02202bc8(void* p) { return false; }

extern "C" bool fn_02202bd0(void* p) { return true; }

extern "C" bool fn_02202bd8(void* p) { return false; }

extern "C" bool fn_02202be0(void* p) { return false; }

extern "C" bool fn_02202be8(void* p) { return true; }

extern "C" void* fn_02202bf4(void*, void*) { return 0; }

extern "C" int fn_02202bfc(const void*) { return 0; }

extern "C" bool fn_02202c04(void* p) { return true; }

extern "C" void* fn_02202c0c(const void*) { return 0; }

extern "C" bool fn_02202c14(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02202c28(void*) {}

extern "C" void* fn_02202c2c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02202c34(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488a4c, data_10488a50, data_10051f7c, Pointer,
                            data_10487c80, data_10487c84, data_10051f6c, Pointer, data_10485ed4,
                            data_10486d3c, data_10051f5c, Pointer, data_10485ed0, data_10486d38,
                            data_10051f4c);

extern "C" bool fn_02202c3c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
