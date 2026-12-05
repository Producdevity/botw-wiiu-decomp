#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/safe_string.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023fe4b4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" int data_100a9e04;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_023fe8ec(void* storage, const void* arg);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_023fe510(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_023fe8ec(storage, a);
    *(const void**)((char*)storage + 12) = &data_100a9e04;
    *(int*)((char*)storage + 24) = 0;
    void* field = (char*)storage + 24;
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

extern "C" bool fn_023fe6ac(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023fe6b8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023fe6c4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023fe6d0(void* p) { return false; }

extern "C" bool fn_023fe6d8(void* p) { return false; }

extern "C" bool fn_023fe6e0(void* p) { return true; }

extern "C" bool fn_023fe6e8(void* p) { return true; }

extern "C" bool fn_023fe6f0(void* p) { return false; }

extern "C" bool fn_023fe6f8(void* p) { return false; }

extern "C" bool fn_023fe700(void* p) { return true; }

extern "C" void* fn_023fe70c(void*, void*) { return 0; }

extern "C" int fn_023fe714(const void*) { return 0; }

extern "C" bool fn_023fe71c(void* p) { return true; }

extern "C" void* fn_023fe724(const void*) { return 0; }

extern "C" bool fn_023fe72c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023fe740(void*) {}

extern "C" void* fn_023fe744(const void*, unsigned int) { return 0; }

extern "C" bool fn_023fe74c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048795c, data_10487960, data_100a9dd8, Pointer,
                            data_10487388, data_10487384, data_100a9dc8, Pointer, data_10487130,
                            data_10487158, data_100a9db8, Token, data_10485ed4, data_10486d3c,
                            data_100a9da8, Token, data_10485ed0, data_10486d38, data_100a9d98);

extern "C" bool fn_023fe754(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_023fe894(void*) {}

extern "C" void fn_023fe898(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02aa9b78(void* object, void* argument);

extern "C" unsigned char data_100a9f70[];

extern "C" void* fn_023fe8ec(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02aa9b78(storage, (void*)a);
    *(const void**)((char*)storage + 12) = data_100a9f70;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

// Observed behavior: set bit 2 in byte at offset 11. Original types and names are unknown.
extern "C" void fn_023fe95c(unsigned char* object) { object[11] |= 4; }

extern "C" unsigned char data_100a9f48[];

extern "C" unsigned char data_100a9f58[];

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_023fea2c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100a9f48;
        fn_030e9be0(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100a9f58;
    }
    fn_030e9be0(self, (char*)self + 20, &key);
}

extern "C" bool fn_023feaf4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023feb00(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023feb0c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023feb18(void* p) { return false; }

extern "C" bool fn_023feb20(void* p) { return false; }

extern "C" bool fn_023feb28(void* p) { return true; }

extern "C" bool fn_023feb30(void* p) { return true; }

extern "C" bool fn_023feb38(void* p) { return false; }

extern "C" bool fn_023feb40(void* p) { return false; }

extern "C" bool fn_023feb48(void* p) { return true; }

extern "C" void* fn_023feb54(void*, void*) { return 0; }

extern "C" int fn_023feb5c(const void*) { return 0; }

extern "C" bool fn_023feb64(void* p) { return true; }

extern "C" void* fn_023feb6c(const void*) { return 0; }

extern "C" bool fn_023feb74(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023feb88(void*) {}

extern "C" void* fn_023feb8c(const void*, unsigned int) { return 0; }

extern "C" bool fn_023feb94(void*, const void*) { return true; }
