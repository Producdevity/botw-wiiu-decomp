#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" int fn_034fcfe4(void* p) { return 32; }

extern "C" int fn_034fcfec(void* p) { return 4; }

extern "C" void fn_034fd098(int value, void* object, int index) {
    *(unsigned char*)((char*)object + index) = 0;
}

struct Object;

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037e58bc(Object*, unsigned);

extern "C" unsigned char data_102d0d98[];

extern "C" void fn_034fd0a8(Object* self, int flags) {
    unsigned char* vtable = data_102d0d98;
    if (self != 0) {
        *(unsigned char**)((char*)self + 24) = vtable;
        fn_037e58bc(self, 0);
        if (flags & 1)
            fn_0308e6d0(self);
    }
}

extern "C" int fn_034fd188(void* p) { return 4; }

extern "C" bool fn_034fd190(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10493c1c, data_10493fc8, data_102d0d08, Pointer,
                            data_10485f08, data_1048b0d8, data_102d0cf8, Pointer, data_10485eec,
                            data_104868ec, data_102d0ce8, Pointer, data_10485ee8, data_10486a8c,
                            data_102d0cd8);

extern "C" bool fn_034fd198(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_102d0e60[];

extern "C" void* fn_034fd3d4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_102d0e60;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_034fd438(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_034fd48c(void*, void*) { return true; }

extern "C" void fn_034fd4f8(void*) {}

extern "C" unsigned data_10555854;

extern "C" float data_10555858;

extern "C" float data_1055585c;

extern "C" unsigned data_10555860;

extern "C" const float data_102d0e58;

extern "C" const float data_102d0e5c;

extern "C" void fn_034fd500() {
    data_10555854 = 0;
    data_10555858 = data_102d0e58;
    data_1055585c = data_102d0e5c;
    data_10555860 = 0x8004efu;
}

extern "C" bool fn_034fd540(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_034fd54c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_034fd558(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_034fd564(void*) { return false; }

extern "C" bool fn_034fd56c(void*) { return false; }

extern "C" bool fn_034fd574(void* p) { return true; }

extern "C" bool fn_034fd57c(void* p) { return false; }

extern "C" bool fn_034fd584(void* p) { return false; }

extern "C" bool fn_034fd58c(void*) { return true; }

extern "C" void fn_034fd594(void*) {}

extern "C" void* fn_034fd598(void*, void*) { return 0; }

extern "C" int fn_034fd5a0(const void*) { return 0; }

extern "C" bool fn_034fd5a8(void*, void*, void*) { return true; }

extern "C" void* fn_034fd5b0(const void*) { return 0; }

extern "C" bool fn_034fd5b8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_034fd5cc(void*) {}

extern "C" void* fn_034fd5d0(const void*, unsigned int) { return 0; }

extern "C" bool fn_034fd5d8(void*, const void*) { return true; }
