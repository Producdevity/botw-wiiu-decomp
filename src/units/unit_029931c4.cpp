#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02992b88(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" void fn_0299314c(void*) {}

extern "C" unsigned char data_101759cc[];

extern "C" unsigned char data_101759b8[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02993150(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101759cc;
        fn_030e9be0(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101759b8;
    }
    fn_030e9be0(self, (char*)self + 36, &key);
}

extern "C" bool fn_029934f8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02993504(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02993510(void*) { return false; }

extern "C" bool fn_02993518(void*) { return false; }

extern "C" bool fn_02993520(void* p) { return true; }

extern "C" bool fn_02993528(void* p) { return false; }

extern "C" bool fn_02993530(void* p) { return false; }

extern "C" bool fn_02993538(void*) { return true; }

extern "C" void fn_02993540(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02993550(const void* object) {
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

extern "C" void* fn_02993558(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02993578(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02993580(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e34c, data_1048e348, data_10175920, Token,
                            data_10485ed8, data_10486e88, data_10175910, Token, data_10485ed0,
                            data_10486d38, data_10175900);

extern "C" bool fn_0299358c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
