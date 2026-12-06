#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0262bf1c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_0262bf70(void* p) { return true; }

extern "C" unsigned char data_100fb354[];

extern "C" unsigned char data_100fb348[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_030e9fac(void*, void*, void*);

extern "C" void fn_0262c014(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100fb354;
        fn_030e9d18(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100fb348;
    }
    fn_030e9fac(self, (char*)self + 36, &key);
}

extern "C" unsigned data_104d78d8;

extern "C" float data_104d78dc;

extern "C" float data_104d78e0;

extern "C" unsigned data_104d78e4;

extern "C" const float data_100fb368;

extern "C" const float data_100fb36c;

extern "C" void fn_0262c088() {
    data_104d78d8 = 0;
    data_104d78dc = data_100fb368;
    data_104d78e0 = data_100fb36c;
    data_104d78e4 = 0x8004efu;
}

extern "C" bool fn_0262c0c8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0262c0d4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0262c0e0(void* p) { return false; }

extern "C" bool fn_0262c0e8(void* p) { return false; }

extern "C" bool fn_0262c0f0(void* p) { return true; }

extern "C" bool fn_0262c0f8(void* p) { return false; }

extern "C" bool fn_0262c100(void* p) { return false; }

extern "C" bool fn_0262c108(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0262c120(const void* object) {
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

extern "C" void* fn_0262c128(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0262c148(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0262c150(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c09c, data_1048c0a0, data_100fb328, Token,
                            data_10485ed8, data_10486e88, data_100fb318, Token, data_10485ed0,
                            data_10486d38, data_100fb308);

extern "C" bool fn_0262c15c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
