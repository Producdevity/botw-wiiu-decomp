#include "botw/virtual_child_forwarding.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_0277e850(void* object, unsigned flags);

extern "C" void fn_026f34b4(void* object, unsigned flags) {
    if (object) {
        fn_0378da14(static_cast<unsigned char*>(object) + 0x5c);
        fn_0277e850(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_026f3510(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" void fn_029509ac(void*);

extern "C" int fn_03185930(void*, void*);

namespace {
struct Owner {
    unsigned char unknown_0[0x3B4];
    void* slot;
};
struct Target {
    unsigned char unknown_0[0x60];
    unsigned short flags;
};
} // namespace

extern "C" void fn_026f3814(void** owner_slot, void* key) {
    Target* target = (Target*)fn_03185930(((Owner*)*owner_slot)->slot, key);
    if (target != 0) {
        unsigned int flags = target->flags;
        flags &= 0xFFFFFFCF;
        target->flags = flags;
    }
    fn_029509ac(*owner_slot);
}

extern "C" bool fn_026f5e00(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_026f5e44(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_026f5e88(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_026f5ffc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026f6008(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026f6014(void* p) { return false; }

extern "C" bool fn_026f601c(void* p) { return false; }

extern "C" bool fn_026f6024(void* p) { return true; }

extern "C" bool fn_026f602c(void* p) { return false; }

extern "C" bool fn_026f6034(void* p) { return false; }

extern "C" bool fn_026f603c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_026f64c0(const void* object) {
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

extern "C" void* fn_026f64c8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026f64e8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026f64f0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c838, data_1048c834, data_10119400, Pointer,
                            data_1048bc40, data_1048bc44, data_101193f0, Pointer, data_10485ed8,
                            data_10486e88, data_101193e0, Pointer, data_10485ed0, data_10486d38,
                            data_101193d0);

extern "C" bool fn_026f6500(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
