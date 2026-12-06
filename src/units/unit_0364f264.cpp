#include "botw/zeroed_pair.h"

extern "C" void* fn_0364e614(void* storage) { return zeroed_pair::construct(storage); }

namespace {
struct VtableDestroyTarget {
    char unknown_0[0xC];
    int* vtable;
};
} // namespace

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_03670f78(void*, void*);

extern "C" int data_10300918;

extern "C" void fn_0364e6d0(void* object, int flags) {
    if (object != 0) {
        static_cast<VtableDestroyTarget*>(object)->vtable = &data_10300918;
        fn_03670f78(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
