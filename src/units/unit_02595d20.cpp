#include "botw/teardown.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"
#include "botw/descriptor_predicate.h"
#include "botw/ghs_intrinsics.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02591884(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

typedef int s32;

extern "C" void fn_02592c40(void*);

extern "C" void fn_02950880(int);

namespace {
struct Object {
    s32 value;
    char unknown_4[0x78];
    s32 flags;
};
} // namespace

extern "C" void fn_02592d54(void* object) {
    fn_02950880(((Object*)object)->value);
    ((Object*)object)->flags &= ~4;
    fn_02592c40(object);
}

namespace {}

extern "C" bool fn_02595704(const void*, int value) {
    return value != 2 && value != 3 && value != 5;
}

typedef unsigned char u8;

extern "C" int fn_0294ee18(void*);

extern "C" int fn_02b67054(void*, int);

extern "C" u8 fn_0259572c(void** object_slot) {
    s32 result = 0;
    if ((fn_02b67054(*object_slot, 1) == 0) && (fn_0294ee18(*object_slot) != 4)) {
        result = 1;
    }
    return result;
}

extern "C" bool fn_02595f48(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_025960bc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025960c8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025960d4(void* p) { return false; }

extern "C" bool fn_025960dc(void* p) { return false; }

extern "C" bool fn_025960e4(void* p) { return true; }

extern "C" bool fn_025960ec(void* p) { return false; }

extern "C" bool fn_025960f4(void* p) { return false; }

extern "C" bool fn_025960fc(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02596260(const void* object) {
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

extern "C" void* fn_02596268(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02596288(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02596290(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b5e0, data_1048b5e4, data_100e7d40, Token,
                            data_10485ed8, data_10486e88, data_100e7d30, Token, data_10485ed0,
                            data_10486d38, data_100e7d20);

extern "C" bool fn_0259629c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_02596358(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" char data_100e7d08[];

extern "C" char data_10263910[];

extern "C" bool fn_025963ac(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_100e7d08;
    return fn_037b82e8(receiver, &descriptor);
}
