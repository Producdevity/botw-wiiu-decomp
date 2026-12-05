#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" bool fn_0245e978(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0245e9bc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<10>(owner, output, key);
}

extern "C" bool fn_0245ea00(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0245ea0c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0245ea18(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0245ea24(void* p) { return false; }

extern "C" bool fn_0245ea2c(void* p) { return false; }

extern "C" bool fn_0245ea34(void* p) { return true; }

extern "C" bool fn_0245ea3c(void* p) { return false; }

extern "C" bool fn_0245ea44(void* p) { return false; }

extern "C" bool fn_0245ea4c(void* p) { return true; }

extern "C" void* fn_0245ea58(void*, void*) { return 0; }

extern "C" int fn_0245ea60(const void*) { return 0; }

extern "C" bool fn_0245ea68(void* p) { return true; }

extern "C" void* fn_0245ea70(const void*) { return 0; }

extern "C" bool fn_0245ea78(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0245ea8c(void*) {}

extern "C" void* fn_0245ea90(const void*, unsigned int) { return 0; }

extern "C" bool fn_0245edb8(void*, const void*) { return true; }
