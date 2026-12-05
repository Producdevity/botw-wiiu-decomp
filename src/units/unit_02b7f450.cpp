#include "botw/teardown.h"
#include "botw/lookup_payload.h"

extern "C" void* fn_02b7dfd8(void* p) { return (char*)p + 16; }

extern "C" void fn_02b7e148(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02b7f678(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}
