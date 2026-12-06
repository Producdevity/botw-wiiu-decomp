#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_027398ac(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_027398e8(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_027399ec(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_02739a40(void* p) { return true; }

extern "C" bool fn_0273a124(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_0273a130(void* p) { return false; }

extern "C" bool fn_0273a138(void* p) { return false; }

extern "C" bool fn_0273a140(void* p) { return true; }

extern "C" bool fn_0273a148(void* p) { return false; }

extern "C" bool fn_0273a150(void* p) { return false; }

extern "C" bool fn_0273a158(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0273a170(const void* object) {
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

extern "C" void* fn_0273a178(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0273a198(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0273a1a0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0273a1ac(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

typedef bool (*Query)(void*);

extern "C" bool fn_0273a1e8(void* p) {
    void* const* vtable = *(void* const* const*)((char*)p + 12);
    return !((Query)vtable[83])(p);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048cab0, data_1048caac, data_10120fa0, Pointer,
                            data_1048b288, data_1048b284, data_10120f90, Pointer, data_10485ed8,
                            data_10486e88, data_10120f80, Pointer, data_10485ed0, data_10486d38,
                            data_10120f70);

extern "C" bool fn_0273a220(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
