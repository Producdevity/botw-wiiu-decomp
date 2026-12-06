#include "botw/teardown.h"

extern "C" void fn_029d5204(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029d5218(void* p) { return true; }

namespace {
struct InferredState {
    unsigned char unknown_0[28];
    int value;
};
struct InferredOwner {
    unsigned char unknown_0[944];
    InferredState* state;
};
struct InferredObject {
    InferredOwner* owner;
};
} // namespace

extern "C" bool fn_029d5240(const void* context) {
    const InferredObject* object = static_cast<const InferredObject*>(context);
    InferredState* state = object->owner->state;
    if (state && state->value != 0 && state->value != 1)
        return true;
    return false;
}
