#include "botw/teardown.h"

extern "C" int fn_036f22bc() { return 1; }

extern "C" void fn_0394338c(int);

extern "C" void fn_036f3768(void* object) { fn_0394338c(*(int*)((char*)object + 696)); }

extern "C" void fn_036e87a8(int);

extern "C" void fn_036f3bfc(void* object) { fn_036e87a8(*(int*)((char*)object + 704)); }

namespace {
struct InferredInner {
    unsigned char padding_0[176];
    unsigned int value;
};

struct InferredObject {
    unsigned char padding_0[696];
    InferredInner* inner;
};
} // namespace

extern "C" unsigned int fn_036f3c04(const InferredObject* object) { return object->inner->value; }

extern "C" unsigned int fn_036f3c10(const InferredObject* object) { return object->inner->value; }

extern "C" unsigned int fn_036f3c1c(const InferredObject* object) { return object->inner->value; }

extern "C" float fn_036f3c74(void* object, void* other) {
    return (*(float*)((char*)other + 16)) * (*(float*)((char*)object + 780));
}

extern "C" int fn_036f3cac(void* object) {
    return (*(unsigned char*)(*(char**)((char*)object + 696) + 420)) & 1;
}

extern "C" int fn_036f3cc4(void* object) {
    return *(int*)(*(char**)(*(char**)((char*)object + 704) + 19020));
}

extern "C" int fn_036f3d00(void* object) {
    return *(int*)(*(char**)(*(char**)((char*)object + 704) + 19020) + 1560);
}

extern "C" double fn_036f53c4(void* object) { return *(double*)((char*)object + 2360); }

extern "C" void fn_036fac20(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_036fac34(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
