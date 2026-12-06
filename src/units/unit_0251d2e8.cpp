#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0251b96c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_0251ba54(void* p) { return true; }

extern "C" bool fn_0251bff0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0251c034(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0251c1a8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0251c1b4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0251c1c0(void* p) { return false; }

extern "C" bool fn_0251c1c8(void* p) { return false; }

extern "C" bool fn_0251c1d0(void* p) { return true; }

extern "C" bool fn_0251c1d8(void* p) { return false; }

extern "C" bool fn_0251c1e0(void* p) { return false; }

extern "C" bool fn_0251c1e8(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0251c4dc(const void* object) {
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

extern "C" void* fn_0251c4e4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0251c504(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0251c50c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b674, data_1048b678, data_100d5988, Token,
                            data_10485ed8, data_10486e88, data_100d5978, Token, data_10485ed0,
                            data_10486d38, data_100d5968);

extern "C" bool fn_0251c518(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_0251c6b8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" void fn_02950880(int);

extern "C" void fn_0378b19c(void*, void*);

struct ProcLink;

extern "C" void fn_0378c734(ProcLink*);

namespace {
struct Object {
    void* owner;
    char unknown_4[0x38 - 4];
    char link[1];
};
} // namespace

extern "C" void fn_0251cb28(void** object) {
    Object* self = (Object*)object;
    fn_0378c734((ProcLink*)self->link);
    fn_0378b19c(self->owner, 0);
    fn_02950880((int)self->owner);
}

extern "C" bool fn_0251d33c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0251d380(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0251d4f4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0251d500(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0251d50c(void* p) { return false; }

extern "C" bool fn_0251d514(void* p) { return false; }

extern "C" bool fn_0251d51c(void* p) { return true; }

extern "C" bool fn_0251d524(void* p) { return true; }

extern "C" bool fn_0251d52c(void* p) { return false; }

extern "C" bool fn_0251d534(void* p) { return false; }

extern "C" bool fn_0251d53c(void* p) { return true; }

extern "C" int fn_0251d830(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

extern "C" void* fn_0251d838(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0251d858(void*, const void*) { return false; }

extern "C" void fn_0251d860(void* receiver) { fn_037b7cd4(receiver, 0xffff); }
