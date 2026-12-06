#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0278c884(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

typedef int s32;

typedef float f32;

extern "C" bool fn_03713060(void*, unsigned, float, int);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" f32 data_1012d2f0;

extern "C" s32 data_1012d2f4;

namespace {
struct Owner {
    char unknown_0[0x394];
    void* slots;
};
} // namespace

extern "C" void fn_0278cc44(void** object) {
    fn_03713060(((Owner*)*object)->slots, 9U, data_1012d2f0, 0);
    fn_037b8284(object, &data_1012d2f4, 0);
}

extern "C" bool fn_0278f0fc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_0278f140(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0278f184(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_0278f1c8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_0278f20c(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0278f380(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0278f38c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0278f398(void* p) { return false; }

extern "C" bool fn_0278f3a0(void* p) { return false; }

extern "C" bool fn_0278f3a8(void* p) { return true; }

extern "C" bool fn_0278f3b0(void* p) { return false; }

extern "C" bool fn_0278f3b8(void* p) { return false; }

extern "C" bool fn_0278f3c0(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0278fb64(const void* object) {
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

extern "C" void* fn_0278fb6c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0278fb8c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0278fb94(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ce04, data_1048ce08, data_1012d268, Token,
                            data_10485ed8, data_10486e88, data_1012d258, Token, data_10485ed0,
                            data_10486d38, data_1012d248);

extern "C" bool fn_0278fba0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
