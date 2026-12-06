#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_026d64f8(void* p) { return true; }

extern "C" bool fn_026d6688(void* p) { return true; }

typedef float f32;

extern "C" float fn_03c6fd44(void*, void*);

namespace {
struct Source {
    char unknown_0[0x204];
    f32 x;
    char unknown_208[0xC];
    f32 y;
    char unknown_218[0xC];
    f32 z;
};

struct Owner {
    Source* source;
    char unknown_4[0x2C];
    void* other;
};

struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
};
} // namespace

extern "C" void fn_026d6690(void* owner) {
    Owner* self = (Owner*)owner;
    Vec3 position;
    Source* source = self->source;

    position.x = source->x;
    position.y = source->y;
    position.z = source->z;
    fn_03c6fd44(&position, self->other);
}

extern "C" bool fn_026d7430(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_026d7474(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_026d75e8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026d75f4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026d7600(void* p) { return false; }

extern "C" bool fn_026d7608(void* p) { return false; }

extern "C" bool fn_026d7610(void* p) { return true; }

extern "C" bool fn_026d7618(void* p) { return false; }

extern "C" bool fn_026d7620(void* p) { return false; }

extern "C" bool fn_026d7628(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_026d791c(const void* object) {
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

extern "C" void* fn_026d7924(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026d7944(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026d794c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c700, data_1048c704, data_101145bc, Token,
                            data_10485ed8, data_10486e88, data_10114584, Token, data_10485ed0,
                            data_10486d38, data_10114574);

extern "C" bool fn_026d7958(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
