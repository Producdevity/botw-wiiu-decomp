#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_025b797c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_025b79b8(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" bool fn_025b7ae0(void* p) { return true; }

typedef int s32;

extern "C" void fn_034c0f1c(void*);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" s32 data_100ec518;

namespace {
const s32 kFlagMask = 0x40000000;

struct Owner {
    unsigned char unknown_0[0x364];
    s32 flags;
    unsigned char unknown_368[0x38];
    void* component;
};
} // namespace

extern "C" void fn_025b7ae8(void** object_slot) {
    Owner* owner = (Owner*)*object_slot;
    owner->flags = (s32)(owner->flags | kFlagMask);
    fn_034c0f1c(owner->component);
    fn_037b8284(object_slot, &data_100ec518, 0);
}

extern "C" void fn_025b8498(void*) {}

extern "C" bool fn_025b8924(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_025b8930(void* p) { return false; }

extern "C" bool fn_025b8938(void* p) { return false; }

extern "C" bool fn_025b8940(void* p) { return true; }

extern "C" bool fn_025b8948(void* p) { return false; }

extern "C" bool fn_025b8950(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_025b8968(const void* object) {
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

extern "C" void* fn_025b8970(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025b8990(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025b8998(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bd38, data_1048bd34, data_100ec4c4, Token,
                            data_10485ed8, data_10486e88, data_100ec48c, Token, data_10485ed0,
                            data_10486d38, data_100ec47c);

extern "C" bool fn_025b89a4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
