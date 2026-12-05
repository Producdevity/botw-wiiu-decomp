#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" int fn_02271140(void* p) { return -1; }

extern "C" int data_10068cc8;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0230924c(void* storage, const void* arg);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0227114c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(128);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0230924c(storage, a);
    *(const void**)((char*)storage + 12) = &data_10068cc8;
    *(int*)((char*)storage + 116) = 0;
    void* field = (char*)storage + 116;
    void* member = (char*)field + 4;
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

extern "C" void fn_022711ec(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" unsigned char data_10068ca4[];

extern "C" unsigned char data_10068cac[];

extern "C" void fn_02306df8(void*);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_02271248(void* self) {
    SafeString key;
    if (true) {
        fn_02306df8(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10068ca4;
        fn_030e9b44(self, (char*)self + 116, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10068cac;
    }
    fn_030e9aa8(self, (char*)self + 120, &key);
}

extern "C" unsigned data_104b19b4;

extern "C" float data_104b19b8;

extern "C" float data_104b19bc;

extern "C" unsigned data_104b19c0;

extern "C" const float data_10068cc0;

extern "C" const float data_10068cc4;

extern "C" void fn_022713b8() {
    data_104b19b4 = 0;
    data_104b19b8 = data_10068cc0;
    data_104b19bc = data_10068cc4;
    data_104b19c0 = 0x8004efu;
}

extern "C" bool fn_022713f8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02271404(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02271410(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0227141c(void* p) { return false; }

extern "C" bool fn_02271424(void* p) { return false; }

extern "C" bool fn_0227142c(void* p) { return true; }

extern "C" bool fn_02271434(void* p) { return true; }

extern "C" bool fn_0227143c(void* p) { return false; }

extern "C" bool fn_02271444(void* p) { return false; }

extern "C" bool fn_0227144c(void* p) { return true; }

extern "C" void* fn_02271458(void*, void*) { return 0; }

extern "C" int fn_02271460(const void*) { return 0; }

extern "C" bool fn_02271468(void* p) { return true; }

extern "C" void* fn_02271470(const void*) { return 0; }

extern "C" bool fn_02271478(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0227148c(void*) {}

extern "C" void* fn_02271490(const void*, unsigned int) { return 0; }

extern "C" bool fn_02271498(void*, const void*) { return true; }
