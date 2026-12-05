#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" bool fn_02c843d8(void* p) { return true; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c84498(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02c844ec(void* p) { return true; }

extern "C" bool fn_02c84ddc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02c84e20(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c84e2c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c84e38(void* p) { return false; }

extern "C" bool fn_02c84e40(void* p) { return false; }

extern "C" bool fn_02c84e48(void* p) { return true; }

extern "C" bool fn_02c84e50(void* p) { return false; }

extern "C" bool fn_02c84e58(void* p) { return false; }

extern "C" bool fn_02c84e60(void* p) { return true; }

extern "C" void* fn_02c84e6c(void*, void*) { return 0; }

extern "C" int fn_02c84e74(const void*) { return 0; }

extern "C" bool fn_02c84e7c(void* p) { return true; }

extern "C" void* fn_02c84e84(const void*) { return 0; }

extern "C" bool fn_02c84e8c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c84ea0(void*) {}

extern "C" void* fn_02c84ea4(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c851ec(void*, const void*) { return true; }

extern "C" bool fn_02c851f4(const unsigned char*) { return false; }
