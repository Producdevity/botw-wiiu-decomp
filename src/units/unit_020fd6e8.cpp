#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_020fd22c(void* p) { return true; }

namespace {
struct Vtable {
    char unknown_0[0x1C];
    void (*method_1c)(void*);
};

struct VtableValueOwner {
    char unknown_0[0xa0];
    int value_a0;
    Vtable* vtable;
};
} // namespace

extern "C" void fn_037946f0(void*, int, int, int, int, float);

extern "C" float data_10020834;

extern "C" void fn_020fd44c(void* self) {
    VtableValueOwner* object = static_cast<VtableValueOwner*>(self);
    Vtable* vtable = object->vtable;
    if (object != 0) {
        vtable->method_1c(&object->value_a0);
        fn_037946f0(self, object->value_a0, 1, 0, 0, data_10020834);
    }
}

extern "C" bool fn_020fd73c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020fd748(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020fd754(void* p) { return false; }

extern "C" bool fn_020fd75c(void* p) { return false; }

extern "C" bool fn_020fd764(void* p) { return true; }

extern "C" bool fn_020fd76c(void* p) { return false; }

extern "C" bool fn_020fd774(void* p) { return false; }

extern "C" bool fn_020fd77c(void* p) { return true; }

extern "C" void* fn_020fd788(void*, void*) { return 0; }

extern "C" int fn_020fd790(const void*) { return 0; }

extern "C" bool fn_020fd798(void* p) { return true; }

extern "C" void* fn_020fd7a0(const void*) { return 0; }

extern "C" bool fn_020fd7a8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020fd7bc(void*) {}

extern "C" void* fn_020fd7c0(const void*, unsigned int) { return 0; }

extern "C" bool fn_020fd7c8(void*, const void*) { return true; }

extern "C" bool fn_020fd7d0(const unsigned char*) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10487830, data_1048782c, data_100207e0, Pointer,
                            data_1048780c, data_10487810, data_100207d0, Pointer, data_10487130,
                            data_10487158, data_10020798, Token, data_10485ed4, data_10486d3c,
                            data_10020788, Token, data_10485ed0, data_10486d38, data_10020778);

extern "C" bool fn_020fd7d8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
