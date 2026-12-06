#include "botw/runtime_type_chain.h"

extern "C" bool fn_02689f34(void* p) { return false; }

namespace {
struct InferredInner {
    unsigned char value;
};

struct InferredObject {
    unsigned char unknown_0[92];
    InferredInner* inner;
};
} // namespace

extern "C" unsigned char fn_0268a1a0(const InferredObject* object) { return object->inner->value; }

extern "C" void fn_0294f720(void*, int, void*);

namespace {
struct Target {
    char unknown_0[0xE8];
    void* const* vtable;
};
} // namespace

extern "C" void fn_0268a320(void** object) {
    Target* target = (Target*)*object;
    ((int (*)(void*))target->vtable[255])(target);
    fn_0294f720(*object, 4, (char*)object + 0x7C);
}

namespace {
typedef unsigned int* (*Method)(void**);

struct Object {
    char unknown_0[0x74];
    int count;
};
} // namespace

extern "C" int fn_0268ad74(void* object, void** other) {
    void* const* vtable;
    if (*((Method)(vtable = *(void* const**)other)[9])(other) == 0x08000043U) {
        ((Object*)object)->count++;
    }
    return 0;
}

extern "C" bool fn_0268b340(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0268b34c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0268b358(void* p) { return false; }

extern "C" bool fn_0268b360(void* p) { return false; }

extern "C" bool fn_0268b368(void* p) { return true; }

extern "C" bool fn_0268b370(void* p) { return true; }

extern "C" bool fn_0268b378(void* p) { return false; }

extern "C" bool fn_0268b380(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0268b398(const void* object) {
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

extern "C" void* fn_0268b3a0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0268b3c0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0268b3c8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0268b3d4(void* p) { return true; }

typedef bool (*Query)(void*);

extern "C" bool fn_0268b3dc(void* p) {
    void* const* vtable = *(void* const* const*)((char*)p + 12);
    return !((Query)vtable[83])(p);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c4a4, data_1048c4a8, data_10109a6c, Pointer,
                            data_1048b288, data_1048b284, data_10109a34, Pointer, data_10485ed8,
                            data_10486e88, data_10109a24, Pointer, data_10485ed0, data_10486d38,
                            data_10109a14);

extern "C" bool fn_0268b414(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
