#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" int data_100190f0;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_022c5338(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_020ce320(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(100);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_022c5338(storage, a);
    *(const void**)((char*)storage + 12) = &data_100190f0;
    void* member = (char*)storage + 92;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020ce3b4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_020ce45c(void* p) { return true; }

typedef int s32;

extern "C" void fn_022c4d7c(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_100190e4;

extern "C" void fn_020ce4cc(void* object) {
    struct Pair {
        const void* data;
        const void* shared;
    } pair;

    fn_022c4d7c(object);
    pair.shared = &data_10263910;
    pair.data = &data_100190e4;
    fn_030e9aa8(object, (char*)object + 0x5C, &pair.data);
}

extern "C" bool fn_020ce574(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020ce580(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020ce58c(void* p) { return false; }

extern "C" bool fn_020ce594(void* p) { return false; }

extern "C" bool fn_020ce59c(void* p) { return true; }

extern "C" bool fn_020ce5a4(void* p) { return false; }

extern "C" bool fn_020ce5ac(void* p) { return false; }

extern "C" bool fn_020ce5b4(void* p) { return true; }

extern "C" void* fn_020ce5c0(void*, void*) { return 0; }

extern "C" int fn_020ce5c8(const void*) { return 0; }

extern "C" bool fn_020ce5d0(void* p) { return true; }

extern "C" void* fn_020ce5d8(const void*) { return 0; }

extern "C" bool fn_020ce5e0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020ce5f4(void*) {}

extern "C" void* fn_020ce5f8(const void*, unsigned int) { return 0; }

extern "C" bool fn_020ce600(void*, const void*) { return true; }

extern "C" bool fn_020ce60c(void* p) { return true; }
