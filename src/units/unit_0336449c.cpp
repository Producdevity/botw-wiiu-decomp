#include "botw/teardown.h"

extern "C" unsigned int fn_0348609c(int);

extern "C" void fn_03489294(void*, int);

extern "C" void fn_0348dc74(void*);

namespace {
struct TargetFlagsClearTarget {
    char unknown_0[8];
    int target;
    char unknown_c[0x38];
    unsigned short flags;
};
} // namespace

extern "C" void fn_0336316c(void* object) {
    unsigned int flags = static_cast<TargetFlagsClearTarget*>(object)->flags;
    flags &= ~0x10;
    static_cast<TargetFlagsClearTarget*>(object)->flags = flags;
    if (fn_0348609c(static_cast<TargetFlagsClearTarget*>(object)->target) != 1) {
        fn_0348dc74(reinterpret_cast<void*>(static_cast<TargetFlagsClearTarget*>(object)->target));
        fn_03489294(reinterpret_cast<void*>(static_cast<TargetFlagsClearTarget*>(object)->target),
                    1);
    }
}

extern "C" void fn_03364488(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
