#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02344874(void*, const void*);

extern "C" unsigned char data_10072b04[];

extern "C" void* fn_022ad7c8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    fn_02344874(storage, arg);
    *(const void**)((char*)storage + 12) = data_10072b04;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022ad82c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_022ad934(void*, void*) { return true; }

extern "C" unsigned data_104b380c;

extern "C" float data_104b3810;

extern "C" float data_104b3814;

extern "C" unsigned data_104b3818;

extern "C" const float data_10072afc;

extern "C" const float data_10072b00;

extern "C" void fn_022ad988() {
    data_104b380c = 0;
    data_104b3810 = data_10072afc;
    data_104b3814 = data_10072b00;
    data_104b3818 = 0x8004efu;
}

extern "C" bool fn_022ad9c8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022ad9d4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022ad9e0(void*) { return false; }

extern "C" bool fn_022ad9e8(void*) { return false; }

extern "C" bool fn_022ad9f0(void* p) { return true; }

extern "C" bool fn_022ad9f8(void* p) { return false; }

extern "C" bool fn_022ada00(void* p) { return false; }

extern "C" bool fn_022ada08(void*) { return true; }

extern "C" void fn_022ada10(void*) {}

extern "C" void* fn_022ada14(void*, void*) { return 0; }

extern "C" int fn_022ada1c(const void*) { return 0; }

extern "C" bool fn_022ada24(void*, void*, void*) { return true; }

extern "C" void* fn_022ada2c(const void*) { return 0; }

extern "C" bool fn_022ada34(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022ada48(void*) {}

extern "C" void* fn_022ada4c(const void*, unsigned int) { return 0; }

extern "C" bool fn_022ada54(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_022ada5c, Token, data_104896d8, data_104896dc,
                            data_10072ae8, Token, data_104877bc, data_104877c0, data_10072ad8,
                            Pointer, data_1048739c, data_104873a0, data_10072ac8, Token,
                            data_10487388, data_10487384, data_10072ab8, Token, data_10487130,
                            data_10487158, data_10072aa8, Pointer, data_10485ed4, data_10486d3c,
                            data_10072a98, Token, data_10485ed0, data_10486d38, data_10072a88);

extern "C" bool fn_022ada5c(const void*, const RuntimeTag* other) {
    return RuntimeType_022ada5c::isDerivedFrom(other);
}
