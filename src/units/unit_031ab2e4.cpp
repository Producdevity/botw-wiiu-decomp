#include "botw/teardown.h"

extern "C" void fn_031a9a74(int a0) {}

namespace {
struct InferredObject {
    unsigned char padding_0[80];
    unsigned int value;
};
} // namespace

extern "C" void fn_031aa454(InferredObject* object) { object->value += 1u; }

extern "C" unsigned data_1054bbe8;

extern "C" float data_1054bbec;

extern "C" float data_1054bbf0;

extern "C" unsigned data_1054bbf4;

extern "C" const float data_1028dcd0;

extern "C" const float data_1028dcd4;

extern "C" void fn_031ab2e4() {
    data_1054bbe8 = 0;
    data_1054bbec = data_1028dcd0;
    data_1054bbf0 = data_1028dcd4;
    data_1054bbf4 = 0x8004efu;
}

extern "C" void fn_031ab494(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_031ab4a8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
