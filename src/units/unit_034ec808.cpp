#include "botw/teardown.h"

extern "C" int fn_034eb730(void* p) { return 8192; }

extern "C" bool fn_034eb738(void* p) { return true; }

namespace {
struct InferredObject {
    unsigned int value;
};
} // namespace

extern "C" bool fn_034eb9dc(const InferredObject* object) { return object->value != 0; }

extern "C" void fn_034ebbfc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
