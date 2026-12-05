#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" const unsigned char data_1029ed5c[];

extern "C" void fn_0327fc84(void* object, unsigned flags);

extern "C" void fn_0327f58c(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table = data_1029ed5c;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 24) =
            dispatch_table;
        fn_0327fc84(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" unsigned data_1054cac0;

extern "C" float data_1054cac4;

extern "C" float data_1054cac8;

extern "C" unsigned data_1054cacc;

extern "C" const float data_1029ec24;

extern "C" const float data_1029ec28;

extern "C" void fn_0327fa60() {
    data_1054cac0 = 0;
    data_1054cac4 = data_1029ec24;
    data_1054cac8 = data_1029ec28;
    data_1054cacc = 0x8004efu;
}

extern "C" void* fn_0327faa0(void* p) { return (char*)p + 44; }

extern "C" bool fn_0327faa8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0327fab4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0327fac0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0327facc(void* p) { return false; }

extern "C" bool fn_0327fad4(void* p) { return false; }

extern "C" bool fn_0327fadc(void* p) { return true; }

extern "C" bool fn_0327fae8(void* p) { return false; }

extern "C" bool fn_0327faf0(void* p) { return true; }

extern "C" void* fn_0327fafc(void*, void*) { return 0; }

extern "C" int fn_0327fb04(const void*) { return 0; }

extern "C" bool fn_0327fb0c(void* p) { return true; }

extern "C" void* fn_0327fb14(const void*) { return 0; }

extern "C" bool fn_0327fb1c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0327fb30(void*) {}

extern "C" void* fn_0327fb34(const void*, unsigned int) { return 0; }

extern "C" bool fn_0327fb3c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10487b18, data_10487b1c, data_1029ebbc, Pointer,
                            data_10487614, data_10487618, data_1029ebac, Pointer, data_10486d78,
                            data_10486e2c, data_1029eb9c, Token, data_10485ed4, data_10486d3c,
                            data_1029eb8c, Token, data_10485ed0, data_10486d38, data_1029eb7c);

extern "C" bool fn_0327fb44(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
