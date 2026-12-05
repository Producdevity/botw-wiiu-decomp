#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_023966e4(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

extern "C" bool fn_02396710(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0239671c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02396728(void* p) { return false; }

extern "C" bool fn_02396730(void* p) { return false; }

extern "C" bool fn_02396738(void* p) { return true; }

extern "C" bool fn_02396740(void* p) { return false; }

extern "C" bool fn_02396748(void* p) { return false; }

extern "C" bool fn_02396750(void* p) { return true; }

extern "C" void* fn_0239675c(void*, void*) { return 0; }

extern "C" int fn_02396764(const void*) { return 0; }

extern "C" bool fn_0239676c(void* p) { return true; }

extern "C" void* fn_02396774(const void*) { return 0; }

extern "C" bool fn_0239677c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02396790(void*) {}

extern "C" void* fn_02396794(const void*, unsigned int) { return 0; }

extern "C" bool fn_0239679c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3_IS(Chain, Pointer, data_104877e8, data_104877e4, data_10097dd4, Pointer,
                               data_104877e0, data_104877dc, data_10097da4, Pointer, data_10485ecc,
                               data_10487120, data_10097cd4);

extern "C" bool fn_0239681c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_023968d8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" const float data_10097e8c;

extern "C" float fn_023968ec(void* p) { return data_10097e8c; }
