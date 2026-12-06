#include "botw/teardown.h"

extern "C" int fn_0203bf78(void* p) { return *reinterpret_cast<int*>(static_cast<char*>(p) + 8); }

extern "C" int fn_0203bf80(void* p) { return *reinterpret_cast<int*>(static_cast<char*>(p) + 12); }

extern "C" void fn_0203c004(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03464c54(void* resource);

extern "C" void fn_03463194(void* resource);

namespace {
struct PairedResourceOwner {
    unsigned char unknown_0[0x30];
    void* first;
    void* second;
};
} // namespace

extern "C" void fn_0203c2e4(void* self) {
    PairedResourceOwner* object = static_cast<PairedResourceOwner*>(self);
    if (object->first != 0) {
        fn_03464c54(object->first);
        object->first = 0;
    }
    if (object->second != 0) {
        fn_03463194(object->second);
        object->second = 0;
    }
}

extern "C" bool fn_0203d2bc(void*) { return true; }

extern "C" unsigned char fn_0203d47c(void* p) { return *(static_cast<unsigned char*>(p) + 56); }

extern "C" void* fn_0203d484(void* p) { return static_cast<char*>(p) + 12; }

struct Opaque_0203d528_Vector3 {
    float x;
    float y;
    float z;
};

struct Opaque_0203d528_Quaternion {
    float x;
    float y;
    float z;
    float w;
};
typedef char QuaternionSize[sizeof(Opaque_0203d528_Quaternion) == 16 ? 1 : -1];

struct Opaque_0203d528 {
    float m[3][3];
};

extern "C" void fn_0201766c(Opaque_0203d528_Quaternion* rotation,
                            const Opaque_0203d528_Vector3* axis, float angle);

extern "C" void fn_0203d48c(Opaque_0203d528* matrix, const Opaque_0203d528_Quaternion* rotation);

extern "C" void fn_0203d528(Opaque_0203d528* matrix, const Opaque_0203d528_Vector3* axis,
                            float angle) {
    Opaque_0203d528_Quaternion rotation;
    fn_0201766c(&rotation, axis, angle);
    fn_0203d48c(matrix, &rotation);
}
