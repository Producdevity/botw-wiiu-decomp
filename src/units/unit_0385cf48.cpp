#include "botw/proc_accessor.h"
#include "botw/teardown.h"

extern "C" void fn_0385c824(ProcAccessor* accessor);

extern "C" void fn_0385c90c(ProcAccessor* accessor, unsigned flags) {
    if (accessor) {
        fn_0385c824(accessor);
        if (flags & 1)
            fn_0308e6d0(accessor);
    }
}

typedef int s32;

typedef unsigned int u32;

extern "C" void fn_030b0cb8(unsigned int*, const unsigned int*);

extern "C" unsigned char data_10549fec[];

extern "C" void fn_0385d448(s32 address) {
    fn_030b0cb8((unsigned int*)(address + 0xC), (u32*)data_10549fec);
    fn_030b0cb8((unsigned int*)(address + 4), (u32*)data_10549fec);
}

namespace {
struct InferredInner {
    unsigned int value;
};

struct InferredObject {
    unsigned char unknown_0[104];
    InferredInner* inner;
};
} // namespace

extern "C" unsigned int fn_0385df04(const InferredObject* object) { return object->inner->value; }
