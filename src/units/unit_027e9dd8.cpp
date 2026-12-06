#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_027e9a40(void* p) { return true; }

extern "C" unsigned char data_1013738c[];

extern "C" unsigned char data_10137398[];

extern "C" unsigned char data_10137384[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

extern "C" void fn_030ea03c(void*, void*, void*);

extern "C" void fn_030e9fac(void*, void*, void*);

extern "C" void fn_027e9d44(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_10137398;
            key.string = (const char*)data_1013738c;
            key_ref = &key;
            fn_030e9ff4(self, (char*)self + 32, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030ea03c(self, (char*)self + 36, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10137384;
    }
    last_ref = key_ref;
    fn_030e9fac(self, (char*)self + 40, last_ref);
}

extern "C" bool fn_027e9e2c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027e9e38(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027e9e44(void* p) { return false; }

extern "C" bool fn_027e9e4c(void* p) { return false; }

extern "C" bool fn_027e9e54(void* p) { return true; }

extern "C" bool fn_027e9e5c(void* p) { return false; }

extern "C" bool fn_027e9e64(void* p) { return false; }

extern "C" bool fn_027e9e6c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_027e9e84(const void* object) {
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

extern "C" void* fn_027e9e8c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027e9eac(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027e9eb4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d038, data_1048d03c, data_10137334, Token,
                            data_10485ed8, data_10486e88, data_10137324, Token, data_10485ed0,
                            data_10486d38, data_10137314);

extern "C" bool fn_027e9ec0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
