#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0293f858(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_0293f894(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0293f95c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0293f9b0(void* p) { return true; }

typedef unsigned char u8;

typedef float f32;

extern "C" void fn_0348e490(void*, float);

extern "C" f32 data_1016bfb4;

namespace {
struct Owner {
    unsigned char unknown_0[0xF4];
    void* component;
};

struct Object {
    Owner* owner;
    unsigned char unknown_4[7];
    u8 flags;
};
} // namespace

extern "C" void fn_0293f9b8(void* object_ptr) {
    Object* object = (Object*)object_ptr;
    void* component = object->owner->component;
    if (component != 0) {
        fn_0348e490(component, data_1016bfb4);
    }
    object->flags = (u8)(object->flags | 4);
}

extern "C" bool fn_029402ac(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_029402f0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02940334(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02940340(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0294034c(void* p) { return false; }

extern "C" bool fn_02940354(void* p) { return false; }

extern "C" bool fn_0294035c(void* p) { return true; }

extern "C" bool fn_02940364(void* p) { return false; }

extern "C" bool fn_0294036c(void* p) { return false; }

extern "C" bool fn_02940374(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_029406ac(const void* object) {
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

extern "C" void* fn_029406b4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_029406d4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_029406dc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e0d4, data_1048e0d0, data_1016bfa4, Token,
                            data_10485ed8, data_10486e88, data_1016bf94, Token, data_10485ed0,
                            data_10486d38, data_1016bf84);

extern "C" bool fn_029406e8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
