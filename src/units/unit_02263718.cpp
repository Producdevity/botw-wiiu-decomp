#include "botw/virtual_callback_forwarding.h"

extern "C" bool fn_02262f24(void* p) { return true; }

extern "C" bool fn_02263940(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0226394c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02263958(void* p) { return false; }

extern "C" bool fn_02263960(void* p) { return false; }

extern "C" bool fn_02263968(void* p) { return true; }

extern "C" bool fn_02263970(void* p) { return false; }

extern "C" bool fn_02263978(void* p) { return false; }

extern "C" bool fn_02263980(void* p) { return true; }

extern "C" void* fn_0226398c(void*, void*) { return 0; }

extern "C" int fn_02263994(const void*) { return 0; }

extern "C" bool fn_0226399c(void* p) { return true; }

extern "C" void* fn_022639a4(const void*) { return 0; }

extern "C" bool fn_022639ac(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022639c0(void*) {}

extern "C" void* fn_022639c4(const void*, unsigned int) { return 0; }

extern "C" bool fn_022639cc(void*, const void*) { return true; }

extern "C" void* fn_022639d4(void* p) { return (char*)p + 16; }
