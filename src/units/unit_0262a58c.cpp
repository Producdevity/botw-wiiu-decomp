#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02629a8c(void* p) { return true; }

struct Opaque_02629cf0_vtable {
    unsigned char unknown_00[28];
    void (*release)(void* handle);
};

struct Opaque_02629cf0 {
    unsigned char unknown_00[84];
    unsigned char handle_54[28];
    unsigned char flag_70;
    unsigned char unknown_71[3];
    Opaque_02629cf0_vtable* vtable_74;
};

extern "C" void fn_02629a94(void* object);

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_02629cf0(Opaque_02629cf0* self) {
    unsigned char cleared = 0;
    self->flag_70 = cleared;
    fn_0378da14(self->handle_54);
    self->vtable_74->release(self->handle_54);
    fn_02629a94(self);
}

extern "C" void fn_02b33e4c(void*);

extern "C" bool fn_0378dacc(void*, void*);

struct Opaque_Vtable_fn_0262a4f4 {
    unsigned char unknown_0[28];
    void (*release)(void*);
};

struct Opaque_Owner_fn_0262a4f4 {
    Opaque_Vtable_fn_0262a4f4* vtable;
};

struct Opaque_fn_0262a4f4 {
    unsigned char unknown_0[48];
    void* source;
    unsigned char unknown_34[32];
    unsigned char slot[28];
    bool pending;
    unsigned char unknown_71[3];
    Opaque_Vtable_fn_0262a4f4* owner;
};

extern "C" bool fn_0262a4f4(Opaque_fn_0262a4f4* object) {
    fn_02b33e4c(object->slot);
    if (fn_0378dacc(object->source, object->slot)) {
        return true;
    }
    bool result = false;
    object->pending = result;
    fn_0378da14(object->slot);
    object->owner->release(object->slot);
    return result;
}

extern "C" bool fn_0262a5e0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_0262a624(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0262a798(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0262a7a4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0262a7b0(void* p) { return false; }

extern "C" bool fn_0262a7b8(void* p) { return false; }

extern "C" bool fn_0262a7c0(void* p) { return true; }

extern "C" bool fn_0262a7c8(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0262aabc(const void* object) {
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

extern "C" void* fn_0262aac4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0262aae4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0262aaec(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_0262aaf8(void* p) { return (char*)p + 16; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c088, data_1048c084, data_100faae4, Token,
                            data_10485ed8, data_10486e88, data_100faad4, Token, data_10485ed0,
                            data_10486d38, data_100faac4);

extern "C" bool fn_0262ab04(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
