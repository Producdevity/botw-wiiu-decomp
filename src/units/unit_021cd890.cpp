#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_023fe510(void*, const void*);

extern "C" unsigned char data_100456d8[];

extern "C" void* fn_021cd59c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    fn_023fe510(storage, arg);
    *(const void**)((char*)storage + 12) = data_100456d8;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021cd600(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_021cd65c(void*, void*) { return true; }

extern "C" unsigned data_104a9ac0;

extern "C" float data_104a9ac4;

extern "C" float data_104a9ac8;

extern "C" unsigned data_104a9acc;

extern "C" const float data_100456d0;

extern "C" const float data_100456d4;

extern "C" void fn_021cd890() {
    data_104a9ac0 = 0;
    data_104a9ac4 = data_100456d0;
    data_104a9ac8 = data_100456d4;
    data_104a9acc = 0x8004efu;
}

extern "C" bool fn_021cd8d0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021cd8dc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021cd8e8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021cd8f4(void*) { return false; }

extern "C" bool fn_021cd8fc(void*) { return false; }

extern "C" bool fn_021cd904(void* p) { return true; }

extern "C" bool fn_021cd90c(void* p) { return false; }

extern "C" bool fn_021cd914(void* p) { return false; }

extern "C" bool fn_021cd91c(void*) { return true; }

extern "C" void fn_021cd924(void*) {}

extern "C" void* fn_021cd928(void*, void*) { return 0; }

extern "C" int fn_021cd930(const void*) { return 0; }

extern "C" bool fn_021cd938(void*, void*, void*) { return true; }

extern "C" void* fn_021cd940(const void*) { return 0; }

extern "C" bool fn_021cd948(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021cd95c(void*) {}

extern "C" void* fn_021cd960(const void*, unsigned int) { return 0; }

extern "C" bool fn_021cd968(void*, const void*) { return true; }
