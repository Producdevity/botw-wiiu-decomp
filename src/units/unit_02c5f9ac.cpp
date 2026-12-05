#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_021fd248(void*, const void*);

extern "C" unsigned char data_101c8180[];

extern "C" void* fn_02c5f8b0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    fn_021fd248(storage, arg);
    *(const void**)((char*)storage + 12) = data_101c8180;
    return storage;
}

extern "C" void fn_021fd2dc(void* object, unsigned flags);

extern "C" void fn_02c5f914(void* object, unsigned flags) {
    teardown::destroy<fn_021fd2dc, 0, 0>(object, flags);
}

extern "C" void fn_021fd338(unsigned char* object);

extern "C" void fn_021fd424(void* object);

extern "C" void fn_02c5f96c(void* object) {
    __schedule_barrier();
    fn_021fd338(static_cast<unsigned char*>(object));
    fn_021fd424(object);
}

extern "C" unsigned data_10513cdc;

extern "C" float data_10513ce0;

extern "C" float data_10513ce4;

extern "C" unsigned data_10513ce8;

extern "C" const float data_101c8178;

extern "C" const float data_101c817c;

extern "C" void fn_02c5f9ac() {
    data_10513cdc = 0;
    data_10513ce0 = data_101c8178;
    data_10513ce4 = data_101c817c;
    data_10513ce8 = 0x8004efu;
}

extern "C" bool fn_02c5f9ec(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c5f9f8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c5fa04(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02c5fa10(void*) { return false; }

extern "C" bool fn_02c5fa18(void*) { return false; }

extern "C" bool fn_02c5fa20(void* p) { return true; }

extern "C" bool fn_02c5fa28(void* p) { return false; }

extern "C" bool fn_02c5fa30(void* p) { return false; }

extern "C" bool fn_02c5fa38(void*) { return true; }

extern "C" void fn_02c5fa40(void*) {}

extern "C" void* fn_02c5fa44(void*, void*) { return 0; }

extern "C" int fn_02c5fa4c(const void*) { return 0; }

extern "C" bool fn_02c5fa54(void*, void*, void*) { return true; }

extern "C" void* fn_02c5fa5c(const void*) { return 0; }

extern "C" bool fn_02c5fa64(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c5fa78(void*) {}

extern "C" void* fn_02c5fa7c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c5fa84(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048fdb4, data_10490eb4, data_101c8168, Pointer,
                            data_10488a34, data_10488a38, data_101c8158, Pointer, data_10485ed4,
                            data_10486d3c, data_101c8148, Pointer, data_10485ed0, data_10486d38,
                            data_101c8138);

extern "C" bool fn_02c5fa8c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
