#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void fn_02210af8(int a0) {}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_022c5338(void*, const void*);

extern "C" unsigned char data_1005530c[];

extern "C" void* fn_02210afc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(92);
        if (!storage)
            return storage;
    }
    fn_022c5338(storage, arg);
    *(const void**)((char*)storage + 12) = data_1005530c;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02210b60(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_02210bbc(void*, void*) { return true; }

extern "C" void fn_02210c00(void*) {}

extern "C" unsigned data_104acca8;

extern "C" float data_104accac;

extern "C" float data_104accb0;

extern "C" unsigned data_104accb4;

extern "C" const float data_10055304;

extern "C" const float data_10055308;

extern "C" void fn_02210c08() {
    data_104acca8 = 0;
    data_104accac = data_10055304;
    data_104accb0 = data_10055308;
    data_104accb4 = 0x8004efu;
}

extern "C" bool fn_02210c48(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02210c54(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02210c60(void*) { return false; }

extern "C" bool fn_02210c68(void*) { return false; }

extern "C" bool fn_02210c70(void* p) { return true; }

extern "C" bool fn_02210c78(void* p) { return false; }

extern "C" bool fn_02210c80(void* p) { return false; }

extern "C" bool fn_02210c88(void*) { return true; }

extern "C" void fn_02210c90(void*) {}

extern "C" void* fn_02210c94(void*, void*) { return 0; }

extern "C" int fn_02210c9c(const void*) { return 0; }

extern "C" bool fn_02210ca4(void*, void*, void*) { return true; }

extern "C" void* fn_02210cac(const void*) { return 0; }

extern "C" bool fn_02210cb4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02210cc8(void*) {}

extern "C" void* fn_02210ccc(const void*, unsigned int) { return 0; }

extern "C" bool fn_02210cd4(void*, const void*) { return true; }

extern "C" bool fn_02210ce0(void* p) { return true; }

extern "C" bool fn_02210ce8(const unsigned char*) { return true; }
