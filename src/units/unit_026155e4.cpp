#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0261540c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_02615460(void* p) { return true; }

extern "C" unsigned char data_100f71d0[];

extern "C" unsigned char data_100f71c4[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030e9fac(void*, void*, void*);

extern "C" void fn_02615570(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100f71d0;
        fn_030e9fac(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100f71c4;
    }
    fn_030e9fac(self, (char*)self + 40, &key);
}

extern "C" unsigned data_104d68c4;

extern "C" float data_104d68c8;

extern "C" float data_104d68cc;

extern "C" unsigned data_104d68d0;

extern "C" const float data_100f71dc;

extern "C" const float data_100f71e0;

extern "C" void fn_026155e4() {
    data_104d68c4 = 0;
    data_104d68c8 = data_100f71dc;
    data_104d68cc = data_100f71e0;
    data_104d68d0 = 0x8004efu;
}

extern "C" bool fn_02615624(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02615630(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0261563c(void* p) { return false; }

extern "C" bool fn_02615644(void* p) { return false; }

extern "C" bool fn_0261564c(void* p) { return true; }

extern "C" bool fn_02615654(void* p) { return false; }

extern "C" bool fn_0261565c(void* p) { return false; }

extern "C" bool fn_02615664(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0261567c(const void* object) {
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

extern "C" void* fn_02615684(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026156a4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026156ac(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bf94, data_1048bf98, data_100f7188, Token,
                            data_10485ed8, data_10486e88, data_100f7178, Token, data_10485ed0,
                            data_10486d38, data_100f7168);

extern "C" bool fn_026156b8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
