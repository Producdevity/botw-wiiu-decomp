#include "botw/teardown.h"

extern "C" const unsigned char data_10047630[];

extern "C" void fn_0327f58c(void* object, unsigned flags);

extern "C" void fn_021d6224(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 24) =
            data_10047630;
        fn_0327f58c(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0327f60c(void*, const void*);

extern "C" unsigned char data_10047500[];

extern "C" void* fn_021d62a4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(80);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0327f60c(storage, a);
    *(const void**)((char*)storage + 12) = data_10047500;
    *(const void**)((char*)storage + 24) = data_10047630;
    return storage;
}

extern "C" unsigned data_104aa11c;

extern "C" float data_104aa120;

extern "C" float data_104aa124;

extern "C" unsigned data_104aa128;

extern "C" const float data_100474f8;

extern "C" const float data_100474fc;

extern "C" void fn_021d6374() {
    data_104aa11c = 0;
    data_104aa120 = data_100474f8;
    data_104aa124 = data_100474fc;
    data_104aa128 = 0x8004efu;
}

extern "C" bool fn_021d63bc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021d63c8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021d63d4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021d63e0(void* p) { return false; }

extern "C" bool fn_021d63e8(void* p) { return false; }
