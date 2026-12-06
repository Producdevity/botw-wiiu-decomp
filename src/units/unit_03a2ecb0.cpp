#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_03a2d8f4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03a2d908(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03a2d9dc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03a2dab0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a28f80(void* object, unsigned flags);

extern "C" void fn_03a2db70(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03a28f80, 0, 0>(object, release_flags);
}

namespace {
struct MatchClearTarget {
    char unknown_0[0x24];
    unsigned int first;
    unsigned int second;
};
} // namespace

extern "C" void fn_03a2de18(void*, void*);

extern "C" void fn_03a2ec34(void* object, unsigned int value) {
    if (value == static_cast<MatchClearTarget*>(object)->first) {
        fn_03a2de18(object, 0);
    }
    if (value == static_cast<MatchClearTarget*>(object)->second) {
        static_cast<MatchClearTarget*>(object)->second = 0U;
    }
}
