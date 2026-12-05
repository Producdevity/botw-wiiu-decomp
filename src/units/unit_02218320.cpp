#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" bool fn_022180d4(void* p) { return true; }

extern "C" void fn_0221688c(void* object, unsigned flags);

extern "C" void fn_02218168(void* object, unsigned flags) {
    teardown::destroy<fn_0221688c, 0, 0>(object, flags);
}

extern "C" unsigned data_104ad1ec;

extern "C" float data_104ad1f0;

extern "C" float data_104ad1f4;

extern "C" unsigned data_104ad1f8;

extern "C" const float data_100573d8;

extern "C" const float data_100573dc;

extern "C" void fn_02218320() {
    data_104ad1ec = 0;
    data_104ad1f0 = data_100573d8;
    data_104ad1f4 = data_100573dc;
    data_104ad1f8 = 0x8004efu;
}

extern "C" bool fn_02218360(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0221836c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02218378(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02218384(void* p) { return false; }

extern "C" bool fn_0221838c(void* p) { return false; }

extern "C" bool fn_02218394(void* p) { return true; }

extern "C" bool fn_0221839c(void* p) { return false; }

extern "C" bool fn_022183a4(void* p) { return false; }

extern "C" bool fn_022183ac(void* p) { return true; }

extern "C" void* fn_022183b8(void*, void*) { return 0; }

extern "C" int fn_022183c0(const void*) { return 0; }

extern "C" bool fn_022183c8(void* p) { return true; }

extern "C" void* fn_022183d0(const void*) { return 0; }

extern "C" bool fn_022183d8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022183ec(void*) {}

extern "C" void* fn_022183f0(const void*, unsigned int) { return 0; }

extern "C" bool fn_022183f8(void*, const void*) { return true; }

extern "C" bool fn_02218400(void* p) { return true; }
