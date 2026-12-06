#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_100a6ad0;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_023e8d38(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_023e8974(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(136);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_023e8d38(storage, a);
    *(const void**)((char*)storage + 12) = &data_100a6ad0;
    void* member = (char*)storage + 128;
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

extern "C" void fn_023e8da4(void* object, unsigned flags);

extern "C" void fn_023e8a08(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_023e8da4, 0, 0>(object, release_flags);
}

namespace {
struct Vtable {
    char unknown_0[0x1C];
    int (*method_1c)(void*);
};

struct VirtualValueSource {
    char unknown_0[0x80];
    int value_80;
    Vtable* vtable;
};
} // namespace

extern "C" void fn_023e8e08(void*);

extern "C" void fn_037946f0(void*, int, int, int, int, float);

extern "C" float data_100a6ac4;

extern "C" void fn_023e8a60(void* self) {
    long mode = 1;
    fn_023e8e08(self);
    static_cast<VirtualValueSource*>(self)->vtable->method_1c(
        &static_cast<VirtualValueSource*>(self)->value_80);
    fn_037946f0(self, static_cast<VirtualValueSource*>(self)->value_80, mode, 0, 0, data_100a6ac4);
}

extern "C" bool fn_023e8b1c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023e8b28(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023e8b34(void* p) { return false; }

extern "C" bool fn_023e8b3c(void* p) { return false; }

extern "C" bool fn_023e8b44(void* p) { return true; }

extern "C" bool fn_023e8b4c(void* p) { return false; }

extern "C" bool fn_023e8b54(void* p) { return false; }

extern "C" bool fn_023e8b5c(void* p) { return true; }

extern "C" void* fn_023e8b68(void*, void*) { return 0; }

extern "C" int fn_023e8b70(const void*) { return 0; }

extern "C" bool fn_023e8b78(void* p) { return true; }

extern "C" void* fn_023e8b80(const void*) { return 0; }

extern "C" bool fn_023e8b88(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023e8b9c(void*) {}

extern "C" void* fn_023e8ba0(const void*, unsigned int) { return 0; }

extern "C" bool fn_023e8ba8(void*, const void*) { return true; }

extern "C" bool fn_023e8bb0(const unsigned char*) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_020ff788(void*, const void*);

extern "C" unsigned char data_100a6c54[];

extern "C" void* fn_023e8d38(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(128);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_020ff788(storage, a);
    *(const void**)((char*)storage + 12) = data_100a6c54;
    *(unsigned*)((char*)storage + 124) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023e8da4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_023e8e00(void* p) { return true; }

extern "C" bool fn_023e90d0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023e90dc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023e90e8(void* p) { return false; }

extern "C" bool fn_023e90f0(void* p) { return false; }

extern "C" bool fn_023e90f8(void* p) { return true; }

extern "C" bool fn_023e9100(void* p) { return false; }

extern "C" bool fn_023e9108(void* p) { return false; }

extern "C" bool fn_023e9110(void* p) { return true; }

extern "C" void* fn_023e911c(void*, void*) { return 0; }

extern "C" int fn_023e9124(const void*) { return 0; }

extern "C" bool fn_023e912c(void* p) { return true; }

extern "C" void* fn_023e9134(const void*) { return 0; }

extern "C" bool fn_023e913c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023e9150(void*) {}

extern "C" void* fn_023e9154(const void*, unsigned int) { return 0; }

extern "C" bool fn_023e915c(void*, const void*) { return true; }

extern "C" bool fn_023e9164(const unsigned char*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048a838, data_1048a83c, data_100a6c20, Pointer,
                            data_10487578, data_1048757c, data_100a6c10, Pointer, data_10487130,
                            data_10487158, data_100a6c00, Token, data_10485ed4, data_10486d3c,
                            data_100a6bf0, Token, data_10485ed0, data_10486d38, data_100a6be0);

extern "C" bool fn_023e916c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
