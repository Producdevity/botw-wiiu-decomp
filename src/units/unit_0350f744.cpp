#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0350f4e4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_0350f538(void* p) { return true; }

extern "C" unsigned char data_102d4260[];

extern "C" unsigned char data_102d4258[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ea0cc(void*, void*, void*);

extern "C" void fn_030e9fac(void*, void*, void*);

extern "C" void fn_0350f6d0(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_102d4260;
        fn_030ea0cc(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_102d4258;
    }
    fn_030e9fac(self, (char*)self + 36, &key);
}

extern "C" bool fn_0350f890(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0350f89c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0350f8a8(void* p) { return false; }

extern "C" bool fn_0350f8b0(void* p) { return false; }

extern "C" bool fn_0350f8b8(void* p) { return true; }

extern "C" bool fn_0350f8c0(void* p) { return false; }

extern "C" bool fn_0350f8c8(void* p) { return false; }

extern "C" bool fn_0350f8d0(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0350f8e8(const void* object) {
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

extern "C" void* fn_0350f8f0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0350f910(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0350f918(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10490248, data_104940e4, data_102d4208, Token,
                            data_10485ed8, data_10486e88, data_102d41f8, Token, data_10485ed0,
                            data_10486d38, data_102d41e8);

extern "C" bool fn_0350f924(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
