#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0259d1ec(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" unsigned char data_100e90d4[];

extern "C" unsigned char data_100e90e4[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_0259d39c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100e90d4;
        fn_030e9d18(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100e90e4;
    }
    fn_030e9aa8(self, (char*)self + 36, &key);
}

extern "C" unsigned data_104d35e4;

extern "C" float data_104d35e8;

extern "C" float data_104d35ec;

extern "C" unsigned data_104d35f0;

extern "C" const float data_100e90f0;

extern "C" const float data_100e90f4;

extern "C" void fn_0259d410() {
    data_104d35e4 = 0;
    data_104d35e8 = data_100e90f0;
    data_104d35ec = data_100e90f4;
    data_104d35f0 = 0x8004efu;
}

extern "C" bool fn_0259d450(void* p) { return false; }

extern "C" bool fn_0259d458(void* p) { return false; }

extern "C" bool fn_0259d460(void* p) { return true; }

extern "C" bool fn_0259d468(void* p) { return false; }

extern "C" bool fn_0259d470(void* p) { return false; }

extern "C" bool fn_0259d478(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0259d490(const void* object) {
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

extern "C" void* fn_0259d498(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0259d4b8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0259d4c0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bc60, data_1048bc64, data_100e908c, Token,
                            data_10485ed8, data_10486e88, data_100e907c, Token, data_10485ed0,
                            data_10486d38, data_100e906c);

extern "C" bool fn_0259d4cc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
