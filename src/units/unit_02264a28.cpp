#include "botw/virtual_callback_forwarding.h"

extern "C" bool fn_02264100(void* p) { return true; }

extern "C" bool fn_02264c50(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02264c5c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02264c68(void* p) { return false; }

extern "C" bool fn_02264c70(void* p) { return false; }

extern "C" bool fn_02264c78(void* p) { return true; }

extern "C" bool fn_02264c80(void* p) { return false; }

extern "C" bool fn_02264c88(void* p) { return false; }

extern "C" bool fn_02264c90(void* p) { return true; }

extern "C" void* fn_02264c9c(void*, void*) { return 0; }

extern "C" int fn_02264ca4(const void*) { return 0; }

extern "C" bool fn_02264cac(void* p) { return true; }

extern "C" void* fn_02264cb4(const void*) { return 0; }

extern "C" bool fn_02264cbc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02264cd0(void*) {}

extern "C" void* fn_02264cd4(const void*, unsigned int) { return 0; }

extern "C" bool fn_02264cdc(void*, const void*) { return true; }
