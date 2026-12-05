#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void fn_024328f0(void* object, unsigned flags);

extern "C" void fn_02436ad4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_024328f0, 0, 0>(object, release_flags);
}

extern "C" bool fn_02437b50(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02437b94(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02437ba0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02437bac(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02437bb8(void* p) { return false; }

extern "C" bool fn_02437bc0(void* p) { return false; }

extern "C" bool fn_02437bc8(void* p) { return true; }

extern "C" bool fn_02437bd0(void* p) { return false; }

extern "C" bool fn_02437bd8(void* p) { return false; }

extern "C" bool fn_02437be0(void* p) { return true; }

extern "C" void* fn_02437bec(void*, void*) { return 0; }

extern "C" int fn_02437bf4(const void*) { return 0; }

extern "C" bool fn_02437bfc(void* p) { return true; }

extern "C" void* fn_02437c04(const void*) { return 0; }

extern "C" bool fn_02437c0c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02437c20(void*) {}

extern "C" void* fn_02437c24(const void*, unsigned int) { return 0; }

extern "C" bool fn_02437dbc(void*, const void*) { return true; }

extern "C" unsigned fn_02437dcc(void* p) { return *(unsigned*)((char*)p + 124); }
