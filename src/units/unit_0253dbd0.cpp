#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0253d930(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0253d984(void* p) { return true; }

extern "C" unsigned char data_100d9ad8[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_0253dafc(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100d9ad8;
    }
    fn_030e9d18(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104cfc18;

extern "C" float data_104cfc1c;

extern "C" float data_104cfc20;

extern "C" unsigned data_104cfc24;

extern "C" const float data_100d9ae8;

extern "C" const float data_100d9aec;

extern "C" void fn_0253dbd0() {
    data_104cfc18 = 0;
    data_104cfc1c = data_100d9ae8;
    data_104cfc20 = data_100d9aec;
    data_104cfc24 = 0x8004efu;
}

extern "C" bool fn_0253dc10(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0253dc1c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0253dc28(void* p) { return false; }

extern "C" bool fn_0253dc30(void* p) { return false; }

extern "C" bool fn_0253dc38(void* p) { return true; }

extern "C" bool fn_0253dc40(void* p) { return false; }

extern "C" bool fn_0253dc48(void* p) { return false; }

extern "C" bool fn_0253dc50(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0253dc68(const void* object) {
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

extern "C" void* fn_0253dc70(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0253dc90(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0253dc98(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b7b8, data_1048b7bc, data_100d9a98, Token,
                            data_10485ed8, data_10486e88, data_100d9a88, Token, data_10485ed0,
                            data_10486d38, data_100d9a78);

extern "C" bool fn_0253dca4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
