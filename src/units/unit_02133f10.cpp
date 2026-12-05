#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02133d14(void* p) { return true; }

extern "C" void* fn_02133d1c(void* p) { return (char*)p + 56; }

extern "C" bool fn_02133d34(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_021328a0(void*, const void*);

extern "C" unsigned char data_10029610[];

extern "C" void* fn_02133d3c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(244);
        if (!storage)
            return storage;
    }
    fn_021328a0(storage, arg);
    *(const void**)((char*)storage + 12) = data_10029610;
    return storage;
}

extern "C" void fn_021329d8(void* object, unsigned flags);

extern "C" void fn_02133da0(void* object, unsigned flags) {
    teardown::destroy<fn_021329d8, 0, 0>(object, flags);
}

extern "C" void fn_02132a6c(void* object);

extern "C" void fn_02133df4(void* object);

extern "C" void fn_02133e54(void* object) {
    __schedule_barrier();
    fn_02132a6c(object);
    fn_02133df4(object);
}

extern "C" void fn_021333d0(void* object);

extern "C" void fn_02133e88(void* object);

extern "C" void fn_02133edc(void* object) {
    __schedule_barrier();
    fn_021333d0(object);
    fn_02133e88(object);
}

extern "C" unsigned data_104a0fd8;

extern "C" float data_104a0fdc;

extern "C" float data_104a0fe0;

extern "C" unsigned data_104a0fe4;

extern "C" const float data_10029608;

extern "C" const float data_1002960c;

extern "C" void fn_02133f10() {
    data_104a0fd8 = 0;
    data_104a0fdc = data_10029608;
    data_104a0fe0 = data_1002960c;
    data_104a0fe4 = 0x8004efu;
}

extern "C" bool fn_02133f50(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02133f5c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02133f68(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02133f74(void*) { return false; }

extern "C" bool fn_02133f7c(void* p) { return true; }

extern "C" bool fn_02133f84(void* p) { return false; }

extern "C" bool fn_02133f8c(void* p) { return false; }

extern "C" void fn_02133f94(void*) {}

extern "C" void* fn_02133f98(void*, void*) { return 0; }

extern "C" int fn_02133fa0(const void*) { return 0; }

extern "C" bool fn_02133fa8(void*, void*, void*) { return true; }

extern "C" void* fn_02133fb0(const void*) { return 0; }

extern "C" bool fn_02133fb8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02133fcc(void*) {}

extern "C" void* fn_02133fd0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02133fd8(void*, const void*) { return true; }

extern "C" bool fn_02133fe8(void*) { return true; }

extern "C" void* fn_02133ff0(void* p) { return (char*)p + 56; }

extern "C" bool fn_02134008(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487b68, data_10487b6c, data_100295f8, Pointer,
                            data_10487b60, data_10487b64, data_100295e8, Pointer, data_10485ed4,
                            data_10486d3c, data_100295d8, Pointer, data_10485ed0, data_10486d38,
                            data_100295c8);

extern "C" bool fn_02134010(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
