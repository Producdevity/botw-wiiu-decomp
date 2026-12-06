#include "botw/teardown.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0265af6c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0265afc0(void* p) { return true; }

typedef int s32;

extern "C" void fn_025964c4(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_101023c0;

namespace {
struct Object {
    char unknown_0[0x4C];
    char member;
};
} // namespace

extern "C" void fn_0265b054(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_025964c4(object);
    registration.second = &data_10263910;
    registration.first = &data_101023c0;
    fn_030e9be0(object, &((Object*)object)->member, &registration.first);
}

extern "C" const float data_101023dc;

extern "C" bool fn_0265b0a8(void* p) { return *(float*)((char*)p + 80) > data_101023dc; }

extern "C" bool fn_0265b320(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0265b32c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0265b338(void* p) { return false; }

extern "C" bool fn_0265b340(void* p) { return false; }

extern "C" bool fn_0265b348(void* p) { return true; }

extern "C" bool fn_0265b350(void* p) { return false; }

extern "C" bool fn_0265b358(void* p) { return false; }

extern "C" bool fn_0265b360(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0265b378(const void* object) {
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

extern "C" void* fn_0265b380(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0265b3a0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0265b3a8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0265b3b4(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_0265b3f0(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c260, data_1048c264, data_101023a8, Pointer,
                            data_1048b288, data_1048b284, data_10102398, Pointer, data_10485ed8,
                            data_10486e88, data_10102388, Pointer, data_10485ed0, data_10486d38,
                            data_10102378);

extern "C" bool fn_0265b3fc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
