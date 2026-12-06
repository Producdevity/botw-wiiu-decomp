#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0251090c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" int fn_02510960() { return 1; }

extern "C" void* fn_033a6198(void*);

extern "C" void fn_02510ef4(char* self, float* out) {
    const float* value = (const float*)fn_033a6198(self + 0x24);
    out[0] = value[0];
    out[1] = value[1];
    out[2] = value[2];
}

extern "C" void fn_025117b8() {}

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" unsigned char data_100d44e8[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_025117bc(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100d44e8;
    }
    fn_030e9d18(self, (char*)self + 32, &key);
}

extern "C" int fn_033aafe8(void*, void*);

extern "C" int fn_02511948(void* object) { return fn_033aafe8(*(void**)object, 0); }

extern "C" float fn_02511ad4(const float* values) { return values[23]; }

extern "C" unsigned data_104ce8ec;

extern "C" float data_104ce8f0;

extern "C" float data_104ce8f4;

extern "C" unsigned data_104ce8f8;

extern "C" const float data_100d4568;

extern "C" const float data_100d456c;

extern "C" void fn_02511d4c() {
    data_104ce8ec = 0;
    data_104ce8f0 = data_100d4568;
    data_104ce8f4 = data_100d456c;
    data_104ce8f8 = 0x8004efu;
}

extern "C" bool fn_02511d8c(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02511f00(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02511f0c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02511f18(void* p) { return false; }

extern "C" bool fn_02511f20(void* p) { return false; }

extern "C" bool fn_02511f28(void* p) { return true; }

extern "C" bool fn_02511f30(void* p) { return false; }

extern "C" bool fn_02511f38(void* p) { return false; }

extern "C" bool fn_02511f40(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_025120a4(const void* object) {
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

extern "C" void* fn_025120ac(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025120cc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025120d4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486e8c, data_10486e90, data_100d43f8, Token,
                            data_10485ed8, data_10486e88, data_100d43e8, Token, data_10485ed0,
                            data_10486d38, data_100d43d8);

extern "C" bool fn_025120e0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
