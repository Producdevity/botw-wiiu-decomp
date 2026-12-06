#include "botw/virtual_child_forwarding.h"
#include "botw/ghs_intrinsics.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_024c009c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_024c00d8(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" void fn_024bdfc8(void*, void*);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0378da14(void* handle);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378da14((char*)object + 0x84);
        fn_024bdfc8(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_024c01b8(void* object, unsigned flags) { destroy(object, flags); }

extern "C" unsigned char data_100c7244[];

extern "C" unsigned char data_100c724c[];

extern "C" const unsigned char data_10263910;

struct AddCarriedBase;

extern "C" void fn_024beb4c(AddCarriedBase*);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_030e9c7c(void*, void*, void*);

extern "C" void fn_024c0220(void* self) {
    SafeString key;
    if (true) {
        fn_024beb4c((AddCarriedBase*)self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100c7244;
        fn_030e9aa8(self, (char*)self + 224, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100c724c;
    }
    fn_030e9c7c(self, (char*)self + 232, &key);
}

extern "C" bool fn_024c04f0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024c04fc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024c0508(void* p) { return false; }

extern "C" bool fn_024c0510(void* p) { return true; }

extern "C" bool fn_024c0518(void* p) { return false; }

extern "C" bool fn_024c0520(void* p) { return false; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_024c0538(const void* object) {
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

extern "C" void* fn_024c0540(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_024c0560(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024c0568(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_024c057c(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b170, data_1048b16c, data_100c7234, Pointer,
                            data_1048b154, data_1048b158, data_100c7224, Pointer, data_10485ed8,
                            data_10486e88, data_100c7214, Pointer, data_10485ed0, data_10486d38,
                            data_100c7204);

extern "C" bool fn_024c0584(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
