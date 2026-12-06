#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_028a0cd8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_028a0d2c(void* p) { return true; }

extern "C" unsigned char data_10152ee4[];

extern "C" unsigned char data_10152ed4[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_028a1128(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10152ee4;
        fn_030e9aa8(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10152ed4;
    }
    fn_030e9aa8(self, (char*)self + 40, &key);
}

extern "C" unsigned data_104ec9d8;

extern "C" float data_104ec9dc;

extern "C" float data_104ec9e0;

extern "C" unsigned data_104ec9e4;

extern "C" const float data_10152ef4;

extern "C" const float data_10152ef8;

extern "C" void fn_028a119c() {
    data_104ec9d8 = 0;
    data_104ec9dc = data_10152ef4;
    data_104ec9e0 = data_10152ef8;
    data_104ec9e4 = 0x8004efu;
}

extern "C" bool fn_028a11dc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028a11e8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028a11f4(void* p) { return false; }

extern "C" bool fn_028a11fc(void* p) { return false; }

extern "C" bool fn_028a1204(void* p) { return true; }

extern "C" bool fn_028a120c(void* p) { return false; }

extern "C" bool fn_028a1214(void* p) { return false; }

extern "C" bool fn_028a121c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_028a1234(const void* object) {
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

extern "C" void* fn_028a123c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028a125c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028a1264(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048da58, data_1048da5c, data_10152e0c, Token,
                            data_10485ed8, data_10486e88, data_10152dfc, Token, data_10485ed0,
                            data_10486d38, data_10152dec);

extern "C" bool fn_028a1270(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
