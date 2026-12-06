#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02582a68(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02582abc(void* p) { return true; }

extern "C" unsigned char data_100e4dc0[];

extern "C" unsigned char data_100e4dd8[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02582be8(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100e4dc0;
        fn_030e9b44(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100e4dd8;
    }
    fn_030e9be0(self, (char*)self + 36, &key);
}

extern "C" bool fn_02582cbc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02582cc8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02582cd4(void* p) { return false; }

extern "C" bool fn_02582cdc(void* p) { return false; }

extern "C" bool fn_02582ce4(void* p) { return true; }

extern "C" bool fn_02582cec(void* p) { return false; }

extern "C" bool fn_02582cf4(void* p) { return false; }

extern "C" bool fn_02582cfc(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02582d14(const void* object) {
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

extern "C" void* fn_02582d1c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02582d3c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02582d44(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bb28, data_1048bb2c, data_100e4d80, Token,
                            data_10485ed8, data_10486e88, data_100e4d70, Token, data_10485ed0,
                            data_10486d38, data_100e4d60);

extern "C" bool fn_02582d50(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
