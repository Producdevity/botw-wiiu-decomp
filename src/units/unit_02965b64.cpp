#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_029653d0(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" int fn_02965424() { return 1; }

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
    char unknown_4[0x28];
    void* other;
};

struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
};
} // namespace

extern "C" void fn_0296542c(void* owner) {
    Owner* self = (Owner*)owner;
    Vec3 position;
    Source* source = self->source;

    position.x = source->x;
    position.y = source->y;
    position.z = source->z;
    fn_03c6fd44(&position, self->other);
}

extern "C" bool fn_02965bb8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02965bfc(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02965d70(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02965d7c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02965d88(void* p) { return false; }

extern "C" bool fn_02965d90(void* p) { return false; }

extern "C" bool fn_02965d98(void* p) { return true; }

extern "C" bool fn_02965da0(void* p) { return false; }

extern "C" bool fn_02965da8(void* p) { return false; }

extern "C" bool fn_02965db0(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_029660a4(const void* object) {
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

extern "C" void* fn_029660ac(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_029660cc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_029660d4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e1a0, data_1048e1a4, data_1016f2dc, Token,
                            data_10485ed8, data_10486e88, data_1016f2cc, Token, data_10485ed0,
                            data_10486d38, data_1016f2bc);

extern "C" bool fn_029660e0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
