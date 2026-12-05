#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" int data_10069010;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_024309b0(void* storage, const void* arg);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02271ae8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(108);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_024309b0(storage, a);
    *(const void**)((char*)storage + 12) = &data_10069010;
    *(int*)((char*)storage + 96) = 0;
    void* field = (char*)storage + 96;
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

extern "C" void fn_02271b88(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void fn_02430a14(void* context);

extern "C" void fn_02271be4(void* context);

extern "C" void fn_02271cd4(void* context) {
    __schedule_barrier();
    fn_02430a14(context);
    fn_02271be4(context);
}

extern "C" unsigned char data_10068fec[];

extern "C" unsigned char data_10068ff4[];

extern "C" void fn_0243800c(void*);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_02271d08(void* self) {
    SafeString key;
    if (true) {
        fn_0243800c(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10068fec;
        fn_030e9b44(self, (char*)self + 96, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10068ff4;
    }
    fn_030e9aa8(self, (char*)self + 100, &key);
}

extern "C" unsigned data_104b19d4;

extern "C" float data_104b19d8;

extern "C" float data_104b19dc;

extern "C" unsigned data_104b19e0;

extern "C" const float data_10068ffc;

extern "C" const float data_10069000;

extern "C" void fn_02271d84() {
    data_104b19d4 = 0;
    data_104b19d8 = data_10068ffc;
    data_104b19dc = data_10069000;
    data_104b19e0 = 0x8004efu;
}

extern "C" bool fn_02271dc4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02271dd0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02271ddc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02271de8(void* p) { return false; }

extern "C" bool fn_02271df0(void* p) { return false; }

extern "C" bool fn_02271df8(void* p) { return true; }

extern "C" bool fn_02271e00(void* p) { return true; }

extern "C" bool fn_02271e08(void* p) { return false; }

extern "C" bool fn_02271e10(void* p) { return false; }

extern "C" bool fn_02271e18(void* p) { return true; }

extern "C" void* fn_02271e24(void*, void*) { return 0; }

extern "C" int fn_02271e2c(const void*) { return 0; }

extern "C" bool fn_02271e34(void* p) { return true; }

extern "C" void* fn_02271e3c(const void*) { return 0; }

extern "C" bool fn_02271e44(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02271e58(void*) {}

extern "C" void* fn_02271e5c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02271e64(void*, const void*) { return true; }

extern "C" bool fn_02271ed0(void* p) { return true; }
