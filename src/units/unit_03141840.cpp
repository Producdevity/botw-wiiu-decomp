#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0313f08c(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_0313f160(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0308e6d0(void*);

struct OwnedBuffer;

extern "C" void fn_0308ead0(OwnedBuffer*);

namespace {
struct OwnedBufferMemberTarget {
    char unknown_0[0x34];
    char block_34[1];
};
} // namespace

extern "C" void fn_0313f2dc(void* object, int flags) {
    if (object != 0) {
        fn_0308ead0(reinterpret_cast<OwnedBuffer*>(
            static_cast<OwnedBufferMemberTarget*>(object)->block_34));
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
