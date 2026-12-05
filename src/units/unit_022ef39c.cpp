#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void fn_02228630(void* object, unsigned flags);

extern "C" void fn_022eeb38(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02228630, 0, 0>(object, release_flags);
}

extern "C" bool fn_022ef3f0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_022ef434(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022ef440(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022ef44c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022ef458(void* p) { return false; }

extern "C" bool fn_022ef460(void* p) { return false; }

extern "C" bool fn_022ef468(void* p) { return true; }

extern "C" bool fn_022ef470(void* p) { return false; }

extern "C" bool fn_022ef478(void* p) { return false; }

extern "C" bool fn_022ef480(void* p) { return true; }

extern "C" void* fn_022ef48c(void*, void*) { return 0; }

extern "C" int fn_022ef494(const void*) { return 0; }

extern "C" bool fn_022ef49c(void* p) { return true; }

extern "C" void* fn_022ef4a4(const void*) { return 0; }

extern "C" bool fn_022ef4ac(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022ef4c0(void*) {}

extern "C" void* fn_022ef4c4(const void*, unsigned int) { return 0; }

extern "C" bool fn_022ef65c(void*, const void*) { return true; }

extern "C" unsigned fn_022ef664(void* p) { return *(unsigned*)(*(char**)((char*)p + 56) + 0); }
