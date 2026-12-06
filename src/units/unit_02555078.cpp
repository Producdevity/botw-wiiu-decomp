#include "botw/teardown.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025531cc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" int fn_02553220() { return 1; }

extern "C" void* fn_033a6198(void*);

extern "C" void fn_02553d08(char* self, float* out) {
    const float* value = (const float*)fn_033a6198(self + 0x20);
    out[0] = value[0];
    out[1] = value[1];
    out[2] = value[2];
}

extern "C" void fn_02554254(int a0, int a1) {}

extern "C" void fn_02554258() {}

extern "C" unsigned data_104d0720;

extern "C" float data_104d0724;

extern "C" float data_104d0728;

extern "C" unsigned data_104d072c;

extern "C" const float data_100dd8c8;

extern "C" const float data_100dd8cc;

extern "C" void fn_02555078() {
    data_104d0720 = 0;
    data_104d0724 = data_100dd8c8;
    data_104d0728 = data_100dd8cc;
    data_104d072c = 0x8004efu;
}

extern "C" bool fn_025550b8(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0255522c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02555238(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02555244(void* p) { return false; }

extern "C" bool fn_0255524c(void* p) { return false; }

extern "C" bool fn_02555254(void* p) { return true; }

extern "C" bool fn_0255525c(void* p) { return false; }

extern "C" bool fn_02555264(void* p) { return false; }

extern "C" bool fn_0255526c(void* p) { return true; }

extern "C" unsigned fn_025553d0(void* p) { return *(unsigned*)((char*)p + 24); }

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

extern "C" void* fn_025553d8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025553f8(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b8dc, data_1048b8d8, data_100dd748, Token,
                            data_10485ed8, data_10486e88, data_100dd738, Token, data_10485ed0,
                            data_10486d38, data_100dd728);

extern "C" bool fn_0255540c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
