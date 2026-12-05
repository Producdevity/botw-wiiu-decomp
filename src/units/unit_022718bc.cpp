#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_10068e70;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_02420210(void* storage, const void* arg);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02271620(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(104);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02420210(storage, a);
    *(const void**)((char*)storage + 12) = &data_10068e70;
    *(int*)((char*)storage + 92) = 0;
    void* field = (char*)storage + 92;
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

extern "C" void fn_022716c0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void fn_02420278(void* context);

extern "C" void fn_0227171c(void* context);

extern "C" void fn_0227180c(void* context) {
    __schedule_barrier();
    fn_02420278(context);
    fn_0227171c(context);
}

extern "C" unsigned char data_10068e58[];

extern "C" unsigned char data_10068e60[];

extern "C" void fn_024202d0(void*);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_02271840(void* self) {
    SafeString key;
    if (true) {
        fn_024202d0(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10068e58;
        fn_030e9b44(self, (char*)self + 92, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10068e60;
    }
    fn_030e9aa8(self, (char*)self + 96, &key);
}

extern "C" unsigned data_104b19c4;

extern "C" float data_104b19c8;

extern "C" float data_104b19cc;

extern "C" unsigned data_104b19d0;

extern "C" const float data_10068e68;

extern "C" const float data_10068e6c;

extern "C" void fn_022718bc() {
    data_104b19c4 = 0;
    data_104b19c8 = data_10068e68;
    data_104b19cc = data_10068e6c;
    data_104b19d0 = 0x8004efu;
}

extern "C" bool fn_022718fc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02271908(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02271914(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02271920(void* p) { return false; }

extern "C" bool fn_02271928(void* p) { return false; }

extern "C" bool fn_02271930(void* p) { return true; }

extern "C" bool fn_02271938(void* p) { return false; }

extern "C" bool fn_02271940(void* p) { return false; }

extern "C" bool fn_02271948(void* p) { return true; }

extern "C" void* fn_02271954(void*, void*) { return 0; }

extern "C" int fn_0227195c(const void*) { return 0; }

extern "C" bool fn_02271964(void* p) { return true; }

extern "C" void* fn_0227196c(const void*) { return 0; }

extern "C" bool fn_02271974(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02271988(void*) {}

extern "C" void* fn_0227198c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02271994(void*, const void*) { return true; }

extern "C" float fn_0227199c(void* p) { return *(float*)(*(char**)((char*)p + 24) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104892f0, data_104892f4, data_10068e38, Pointer,
                            data_104892e8, data_104892ec, data_10068e28, Pointer, data_104892e0,
                            data_104892e4, data_10068e18, Token, data_10485ed4, data_10486d3c,
                            data_10068e08, Token, data_10485ed0, data_10486d38, data_10068df8);

extern "C" bool fn_022719a8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
