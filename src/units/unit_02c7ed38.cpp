#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c7e804(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02c7e858(const unsigned char*) { return false; }

extern "C" void fn_02c7e860(void*) {}

extern "C" bool fn_02c7ef60(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02c7efa4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c7efb0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c7efbc(void* p) { return false; }

extern "C" bool fn_02c7efc4(void* p) { return false; }

extern "C" bool fn_02c7efcc(void* p) { return true; }

extern "C" bool fn_02c7efd4(void* p) { return true; }

extern "C" bool fn_02c7efdc(void* p) { return false; }

extern "C" bool fn_02c7efe4(void* p) { return false; }

extern "C" bool fn_02c7efec(void* p) { return true; }

extern "C" void* fn_02c7eff8(void*, void*) { return 0; }

extern "C" int fn_02c7f000(const void*) { return 0; }

extern "C" bool fn_02c7f008(void* p) { return true; }

extern "C" void* fn_02c7f010(const void*) { return 0; }

extern "C" bool fn_02c7f018(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c7f02c(void*) {}

extern "C" void* fn_02c7f030(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c7f1c8(void*, const void*) { return true; }
