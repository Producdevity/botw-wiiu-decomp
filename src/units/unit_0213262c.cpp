#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_022c5338(void*, const void*);

extern "C" unsigned char data_10029280[];

extern "C" void* fn_02132554(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(92);
        if (!storage)
            return storage;
    }
    fn_022c5338(storage, arg);
    *(const void**)((char*)storage + 12) = data_10029280;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021325b8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_02132614(void*, void*) { return true; }

extern "C" void fn_02132624(void*) {}

extern "C" unsigned data_104a0e68;

extern "C" float data_104a0e6c;

extern "C" float data_104a0e70;

extern "C" unsigned data_104a0e74;

extern "C" const float data_10029278;

extern "C" const float data_1002927c;

extern "C" void fn_0213262c() {
    data_104a0e68 = 0;
    data_104a0e6c = data_10029278;
    data_104a0e70 = data_1002927c;
    data_104a0e74 = 0x8004efu;
}

extern "C" bool fn_0213266c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02132678(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02132684(void*) { return false; }

extern "C" bool fn_0213268c(void*) { return false; }

extern "C" bool fn_02132694(void* p) { return true; }

extern "C" bool fn_0213269c(void* p) { return false; }

extern "C" bool fn_021326a4(void* p) { return false; }

extern "C" bool fn_021326ac(void*) { return true; }

extern "C" void fn_021326b4(void*) {}

extern "C" void* fn_021326b8(void*, void*) { return 0; }

extern "C" int fn_021326c0(const void*) { return 0; }

extern "C" bool fn_021326c8(void*, void*, void*) { return true; }

extern "C" void* fn_021326d0(const void*) { return 0; }

extern "C" bool fn_021326d8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021326ec(void*) {}

extern "C" void* fn_021326f0(const void*, unsigned int) { return 0; }

extern "C" bool fn_021326f8(void*, const void*) { return true; }

extern "C" bool fn_02132704(void* p) { return true; }

extern "C" bool fn_02132718(const unsigned char*) { return true; }
