#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02107274(void*, const void*);

extern "C" unsigned char data_10034d18[];

extern "C" void* fn_0216fa3c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02107274(storage, a);
    *(const void**)((char*)storage + 12) = data_10034d18;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_021072d8(void* object, unsigned flags);

extern "C" void fn_0216faa8(void* object, unsigned flags) {
    teardown::destroy<fn_021072d8, 0, 0>(object, flags);
}

extern "C" void fn_0307a248(int value);

namespace {
struct VTable {
    char unknown_0[0x35C];
    void (*method_35c)(void*);
};

struct Owner {
    char unknown_0[0xE8];
    VTable* vtable;
};

struct OwnerValuePointer {
    Owner* owner;
    char unknown_4[0xC];
    int* value;
};
} // namespace

extern "C" void fn_0216fb60(void* object) {
    OwnerValuePointer* self = static_cast<OwnerValuePointer*>(object);
    fn_0307a248(*self->value);
    Owner* owner = self->owner;
    owner->vtable->method_35c(owner);
}

extern "C" bool fn_0216fdd0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0216fddc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0216fde8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0216fdf4(void*) { return false; }

extern "C" bool fn_0216fdfc(void*) { return false; }

extern "C" bool fn_0216fe04(void* p) { return true; }

extern "C" bool fn_0216fe0c(void* p) { return false; }

extern "C" bool fn_0216fe14(void* p) { return false; }

extern "C" bool fn_0216fe1c(void*) { return true; }

extern "C" void fn_0216fe24(void*) {}

extern "C" void* fn_0216fe28(void*, void*) { return 0; }

extern "C" int fn_0216fe30(const void*) { return 0; }

extern "C" bool fn_0216fe38(void*, void*, void*) { return true; }

extern "C" void* fn_0216fe40(const void*) { return 0; }

extern "C" bool fn_0216fe48(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0216fe5c(void*) {}

extern "C" void* fn_0216fe60(const void*, unsigned int) { return 0; }

extern "C" bool fn_0216fe68(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488018, data_1048801c, data_10034ce0, Pointer,
                            data_10487894, data_10487898, data_10034cd0, Pointer, data_10485ed4,
                            data_10486d3c, data_10034cc0, Pointer, data_10485ed0, data_10486d38,
                            data_10034cb0);

extern "C" bool fn_0216fe74(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
