#include "botw/teardown.h"

extern "C" void fn_034fabfc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

namespace {
struct InferredObject {
    unsigned char value;
};
} // namespace

extern "C" unsigned int fn_034fb8f8(const InferredObject* object) {
    return ((static_cast<unsigned int>(object->value) >> 2) & 0x1u);
}

struct Opaque_034fbaa8 {
    unsigned char padding_0[8];
    unsigned char value;
};

extern "C" unsigned int fn_034fbaa8(const Opaque_034fbaa8* object) {
    return (static_cast<unsigned int>(object->value) & 0x1u);
}

extern "C" void fn_034fbc28(void* p, const void* q) {
    *(unsigned*)((char*)p + 12) = *(const unsigned*)((const char*)q + 0);
}

extern "C" unsigned fn_034fbfbc(void* p) { return *(unsigned*)((char*)p + 12); }

extern "C" int data_1046ffac;

extern "C" void fn_034fc2c4(int value) { data_1046ffac = value; }

extern "C" int data_1046ffb0;

extern "C" void fn_034fc2d0(int value) { data_1046ffb0 = value; }
