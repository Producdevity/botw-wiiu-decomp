#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0288d544(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_0288d580(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0288d640(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0288d694(void* p) { return true; }

typedef signed char s8;

typedef int s32;

typedef float f32;

namespace {
struct Object {
    s32 id;
    char unknown_4[0x30];
    s8 flag;
};

struct Target {
    char unknown_0[0x6C];
    f32 current;
    f32 previous;
};
} // namespace

extern "C" void fn_02950880(int);

extern "C" void* fn_02b757a8(int);

extern "C" void fn_0288dfec(void* self) {
    Object* object = (Object*)self;
    object->flag = 0;
    fn_02950880(object->id);
    Target* target = (Target*)fn_02b757a8(object->id);
    if (target != 0) {
        target->previous = target->current;
    }
}

extern "C" bool fn_0288e624(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0288e668(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0288e7dc(void* p) { return false; }

extern "C" bool fn_0288e7e4(void* p) { return false; }

extern "C" bool fn_0288e7ec(void* p) { return true; }

extern "C" bool fn_0288e7f4(void* p) { return false; }

extern "C" bool fn_0288e7fc(void* p) { return false; }

extern "C" bool fn_0288e804(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0288eaf8(const void* object) {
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

extern "C" void* fn_0288eb00(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0288eb20(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0288eb28(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d8fc, data_1048d8f8, data_1014ede4, Token,
                            data_10485ed8, data_10486e88, data_1014edd4, Token, data_10485ed0,
                            data_10486d38, data_1014edc4);

extern "C" bool fn_0288eb34(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
