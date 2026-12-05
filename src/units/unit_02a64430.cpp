#include "botw/teardown.h"
#include "botw/descriptor_predicate.h"

extern "C" bool fn_02a63ff4(void* p) { return false; }

extern "C" bool fn_02a63ffc(void* p) { return false; }

extern "C" bool fn_02a64004(void* p) { return true; }

extern "C" bool fn_02a64014(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0314b124(void*, const void*);

extern "C" unsigned char data_10190b8c[];

extern "C" void* fn_02a64020(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0314b124(storage, arg);
    *(const void**)((char*)storage + 12) = data_10190b8c;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a64084(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02a6410c(void* p) { return false; }

extern "C" bool fn_02a64114(void* p) { return false; }

extern "C" bool fn_02a6411c(void* p) { return true; }

extern "C" bool fn_02a6412c(void* p) { return true; }

extern "C" unsigned char data_10190c2c[];

extern "C" void* fn_02a64138(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0314b124(storage, arg);
    *(const void**)((char*)storage + 12) = data_10190c2c;
    return storage;
}

extern "C" void fn_02a6419c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02a64290(void* p) { return false; }

extern "C" bool fn_02a64298(void* p) { return false; }

extern "C" bool fn_02a642a0(void* p) { return true; }

extern "C" bool fn_02a642b0(void* p) { return true; }

extern "C" unsigned char data_10190ea8[];

extern "C" void* fn_02a642bc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0314b124(storage, a);
    *(const void**)((char*)storage + 12) = data_10190ea8;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_02a64328(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" const int data_10190e90;

extern "C" const int data_10263910;

extern "C" void fn_0314b498(void* receiver, void* object, const void* descriptor);

extern "C" void fn_02a643ac(void* receiver, char* base) {
    char* object = base + 20;
    if (object) {
        descriptor_predicate::Descriptor descriptor;
        descriptor.dispatch = &data_10263910;
        descriptor.payload = &data_10190e90;
        fn_0314b498(receiver, object, &descriptor);
    }
}
