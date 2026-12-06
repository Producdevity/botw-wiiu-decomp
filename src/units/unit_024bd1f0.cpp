#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_024bcf14(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_024bcf68(void* p) { return true; }

extern "C" unsigned char data_100c6764[];

extern "C" unsigned char data_100c6758[];

extern "C" unsigned char data_100c6748[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" bool fn_030e9d18(const void*, void*, const void*);

extern "C" void fn_024bd15c(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_100c6758;
            key.string = (const char*)data_100c6764;
            key_ref = &key;
            fn_030e9be0(self, (char*)self + 32, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9d18(self, (char*)self + 36, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100c6748;
    }
    last_ref = key_ref;
    fn_030e9d18(self, (char*)self + 40, last_ref);
}

extern "C" unsigned data_104cb0e8;

extern "C" float data_104cb0ec;

extern "C" float data_104cb0f0;

extern "C" unsigned data_104cb0f4;

extern "C" const float data_100c6770;

extern "C" const float data_100c6774;

extern "C" void fn_024bd1f0() {
    data_104cb0e8 = 0;
    data_104cb0ec = data_100c6770;
    data_104cb0f0 = data_100c6774;
    data_104cb0f4 = 0x8004efu;
}

extern "C" bool fn_024bd230(void* p) { return false; }

extern "C" bool fn_024bd238(void* p) { return false; }

extern "C" bool fn_024bd240(void* p) { return true; }

extern "C" bool fn_024bd248(void* p) { return false; }

extern "C" bool fn_024bd250(void* p) { return false; }

extern "C" bool fn_024bd258(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_024bd270(const void* object) {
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

extern "C" void* fn_024bd278(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_024bd298(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024bd2a0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b144, data_1048b148, data_100c6714, Token,
                            data_10485ed8, data_10486e88, data_100c6704, Token, data_10485ed0,
                            data_10486d38, data_100c66f4);

extern "C" bool fn_024bd2ac(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
