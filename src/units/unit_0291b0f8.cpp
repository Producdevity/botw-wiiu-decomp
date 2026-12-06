#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0291a998(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" void fn_0291b054() {}

extern "C" void fn_0291af8c(void*, int);

extern "C" void fn_037b8284(void* receiver, const void* key, void* value);

extern "C" unsigned char data_10164d8c[];

extern "C" void fn_0291b058(void* self, void* value) {
    fn_0291af8c(self, 0);
    const void* key = data_10164d8c;
    fn_037b8284(self, key, value);
}

extern "C" unsigned char data_10164d94[];

extern "C" void fn_0291b0a8(void* self, void* value) {
    fn_0291af8c(self, 1);
    const void* key = data_10164d94;
    fn_037b8284(self, key, value);
}

extern "C" bool fn_0291b320(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0291b32c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0291b338(void* p) { return false; }

extern "C" bool fn_0291b340(void* p) { return false; }

extern "C" bool fn_0291b348(void* p) { return true; }

extern "C" bool fn_0291b350(void* p) { return true; }

extern "C" bool fn_0291b358(void* p) { return false; }

extern "C" bool fn_0291b360(void* p) { return false; }

extern "C" bool fn_0291b368(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0291b380(const void* object) {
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

extern "C" void* fn_0291b388(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0291b3a8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0291b3b0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048de40, data_1048de3c, data_10164d0c, Token,
                            data_10485ed8, data_10486e88, data_10164cfc, Token, data_10485ed0,
                            data_10486d38, data_10164cec);

extern "C" bool fn_0291b3bc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
