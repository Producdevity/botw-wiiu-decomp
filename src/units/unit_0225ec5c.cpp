#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void fn_02b2c7ec(void* object, unsigned flags);

extern "C" void fn_02341de0(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_0225eb54(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        fn_02b2c7ec(static_cast<unsigned char*>(object) + 432, 2);
        fn_02341de0(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" unsigned data_104b0ae0;

extern "C" float data_104b0ae4;

extern "C" float data_104b0ae8;

extern "C" unsigned data_104b0aec;

extern "C" const float data_10064f9c;

extern "C" const float data_10064fa0;

extern "C" void fn_0225ec5c() {
    data_104b0ae0 = 0;
    data_104b0ae4 = data_10064f9c;
    data_104b0ae8 = data_10064fa0;
    data_104b0aec = 0x8004efu;
}

extern "C" bool fn_0225ec9c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0225eca8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0225ecb4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0225ecc0(void* p) { return false; }

extern "C" bool fn_0225ecc8(void* p) { return false; }

extern "C" bool fn_0225ecd0(void* p) { return true; }

extern "C" bool fn_0225ecd8(void* p) { return false; }

extern "C" bool fn_0225ece0(void* p) { return false; }

extern "C" bool fn_0225ece8(void* p) { return true; }

extern "C" void* fn_0225ecf4(void*, void*) { return 0; }

extern "C" int fn_0225ecfc(const void*) { return 0; }

extern "C" bool fn_0225ed04(void* p) { return true; }

extern "C" void* fn_0225ed0c(const void*) { return 0; }

extern "C" bool fn_0225ed14(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0225ed28(void*) {}

extern "C" void* fn_0225ed2c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0225ed34(void*, const void*) { return true; }
