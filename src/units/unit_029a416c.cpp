#include "botw/runtime_type_chain.h"

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

struct DualInterfaceObject;

extern "C" void fn_039883bc(DualInterfaceObject* object, unsigned flags);

extern "C" void fn_0251238c(void* object, unsigned flags);

extern "C" void fn_029a326c(void* object, unsigned flags) {
    if (object) {
        unsigned char* bytes = static_cast<unsigned char*>(object);
        fn_0378da14(bytes + 360);
        fn_0378da14(bytes + 344);
        fn_0378da14(bytes + 260);
        fn_039883bc(reinterpret_cast<DualInterfaceObject*>(bytes + 212), 2);
        fn_0251238c(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

namespace {
struct InferredObject {
    unsigned char unknown_0[372];
    unsigned short value;
};
} // namespace

extern "C" unsigned int fn_029a3750(const InferredObject* object) {
    return ((static_cast<unsigned int>(object->value) >> 1) & 0x1u);
}

extern "C" bool fn_029a4394(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_029a43a0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_029a43ac(void* p) { return false; }

extern "C" bool fn_029a43b4(void* p) { return false; }

extern "C" bool fn_029a43bc(void* p) { return true; }

extern "C" bool fn_029a43c4(void* p) { return false; }

extern "C" bool fn_029a43cc(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_029a43e4(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

namespace {
struct PointerArray {
    unsigned int count;
    void* const* entries;
    bool contains(unsigned int index) const {
        return static_cast<unsigned int>(index) < static_cast<unsigned int>(count);
    }
};

struct ObjectFields {
    unsigned char unknown_0[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_029a43ec(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_029a440c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_029a4414(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048e3a8, data_1048e3ac, data_101774f8, Pointer,
                            data_1048b61c, data_1048b618, data_10177490, Pointer, data_10485ed8,
                            data_10486e88, data_10177480, Pointer, data_10485ed0, data_10486d38,
                            data_10177470);

extern "C" bool fn_029a4420(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
