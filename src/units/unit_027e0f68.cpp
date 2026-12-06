#include "botw/teardown.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_029198b0(void* object, unsigned flags);

extern "C" void fn_027e0a60(void* object, unsigned flags) {
    teardown::destroy<fn_029198b0, 0, 0>(object, flags);
}

extern "C" unsigned data_104e5768;

extern "C" float data_104e576c;

extern "C" float data_104e5770;

extern "C" unsigned data_104e5774;

extern "C" const float data_101351f0;

extern "C" const float data_101351f4;

extern "C" void fn_027e0f68() {
    data_104e5768 = 0;
    data_104e576c = data_101351f0;
    data_104e5770 = data_101351f4;
    data_104e5774 = 0x8004efu;
}

extern "C" bool fn_027e0fa8(void* p) { return false; }

extern "C" bool fn_027e0fb0(void* p) { return false; }

extern "C" bool fn_027e0fb8(void* p) { return true; }

extern "C" bool fn_027e0fc0(void* p) { return false; }

extern "C" bool fn_027e0fc8(void* p) { return false; }

extern "C" bool fn_027e0fd0(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_027e0fe8(const void* object) {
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

extern "C" void* fn_027e0ff0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027e1010(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027e1018(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_027e1024(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_027e1060(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048cf68, data_1048cf64, data_101351a0, Pointer,
                            data_1048cf60, data_1048cf5c, data_10135190, Pointer, data_10485ed8,
                            data_10486e88, data_10135180, Pointer, data_10485ed0, data_10486d38,
                            data_10135170);

extern "C" bool fn_027e109c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
