#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02584548(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_0258459c(void* p) { return true; }

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" unsigned char data_100e54bc[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_025856d4(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100e54bc;
    }
    fn_030e9aa8(self, (char*)self + 32, &key);
}

extern "C" bool fn_02585780(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_025858f4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02585900(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0258590c(void* p) { return false; }

extern "C" bool fn_02585914(void* p) { return false; }

extern "C" bool fn_0258591c(void* p) { return true; }

extern "C" bool fn_02585924(void* p) { return false; }

extern "C" bool fn_0258592c(void* p) { return false; }

extern "C" bool fn_02585934(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02585a98(const void* object) {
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

extern "C" void* fn_02585aa0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02585ac0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02585ac8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bb4c, data_1048bb48, data_100e543c, Token,
                            data_10485ed8, data_10486e88, data_100e542c, Token, data_10485ed0,
                            data_10486d38, data_100e541c);

extern "C" bool fn_02585ad4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
