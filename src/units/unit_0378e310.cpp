#include "botw/ghs_intrinsics.h"
#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"

extern "C" void* data_1047c244;

extern "C" bool fn_0378f210(void* system);

extern "C" void fn_030bb668(void* context);

extern "C" void* fn_0378d87c(void* context) {
    if (fn_0378f210(data_1047c244))
        return 0;
    fn_030bb668(context);
    return context;
}

namespace {
struct State {
    unsigned char unknown_0[84];
    unsigned char category;
};
struct StateLookupSource {
    unsigned char unknown_0[60];
    unsigned generation;
    State* state;
};
} // namespace

extern "C" void* fn_0378d8dc(void* context, int index, unsigned char checked) {
    const StateLookupSource* object = static_cast<const StateLookupSource*>(context);
    if (index != -1 && object->generation == static_cast<unsigned>(index)) {
        State* state = object->state;
        if (checked)
            return state;
        if (state && state->category != 3)
            return state;
    }
    return 0;
}

extern "C" void fn_030bb69c(void* context);

extern "C" void fn_0378d9e0(void* context) {
    __schedule_barrier();
    fn_030bb668(context);
    fn_030bb69c(context);
}

struct HandleTarget {
    char unknown_0[0x50];
    int index;
};

struct HandleSlot {
    void* target;
    int index;
    bool active;
};

extern "C" bool fn_0378da58(const HandleSlot* slot, const HandleTarget* target) {
    if (slot->index != -1 && target != 0) {
        return slot->index == target->index;
    }
    return false;
}

struct Handle {
    void* owner;
    int index;
    unsigned char checked;
};
extern "C" void* fn_0378d8dc(void*, int, unsigned char);

extern "C" bool fn_0378da88(void* context) {
    const Handle* handle = static_cast<const Handle*>(context);
    if (handle->index == -1)
        return false;
    return fn_0378d8dc(handle->owner, handle->index, handle->checked) != 0;
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0378e42c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0378e500(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
