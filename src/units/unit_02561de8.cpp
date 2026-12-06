#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02561990(void* p) { return false; }

extern "C" bool fn_02561998(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025619a4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025619b0(void*) { return false; }

extern "C" bool fn_025619b8(void*) { return false; }

extern "C" bool fn_025619c0(void* p) { return true; }

extern "C" bool fn_025619c8(void* p) { return false; }

extern "C" bool fn_025619d0(void*) { return true; }

extern "C" void fn_025619d8(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_025619e8(const void* object) {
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

extern "C" void* fn_025619f0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02561a10(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02561a18(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02561a9c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" void fn_02561cc8(void*) {}

extern "C" unsigned char data_100e0304[];

extern "C" unsigned char data_100e02f0[];

extern "C" unsigned char data_100e0310[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ea03c(void*, void*, void*);

extern "C" void fn_030ea0cc(void*, void*, void*);

extern "C" void fn_030ea1ac(void*, void*, void*);

extern "C" void fn_02561ccc(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_100e02f0;
            key.string = (const char*)data_100e0304;
            key_ref = &key;
            fn_030ea03c(self, (char*)self + 32, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030ea0cc(self, (char*)self + 36, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100e0310;
    }
    last_ref = key_ref;
    fn_030ea1ac(self, (char*)self + 40, last_ref);
}

extern "C" void fn_02a19850(void* manager, void* entry, void* extra);

extern "C" void* data_10463748;

namespace {
struct Manager {
    char unknown_0[0xA70];
    float value;
};
struct Object {
    void* entry;
    char unknown_4[0x24];
    float* output;
};
} // namespace

extern "C" void fn_02561d60(void* object) {
    void* manager = data_10463748;
    if (manager != 0) {
        void* entry = ((Object*)object)->entry;
        if (entry != 0) {
            fn_02a19850(manager, entry, 0);
            *((Object*)object)->output = ((Manager*)manager)->value;
        }
    }
}

extern "C" unsigned data_104d0d3c;

extern "C" float data_104d0d40;

extern "C" float data_104d0d44;

extern "C" unsigned data_104d0d48;

extern "C" const float data_100e0320;

extern "C" const float data_100e0324;

extern "C" void fn_02561de8() {
    data_104d0d3c = 0;
    data_104d0d40 = data_100e0320;
    data_104d0d44 = data_100e0324;
    data_104d0d48 = 0x8004efu;
}

extern "C" bool fn_02561e28(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02561e34(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02561e40(void*) { return false; }

extern "C" bool fn_02561e48(void*) { return false; }

extern "C" bool fn_02561e50(void* p) { return true; }

extern "C" bool fn_02561e58(void* p) { return false; }

extern "C" bool fn_02561e60(void* p) { return false; }

extern "C" bool fn_02561e68(void*) { return true; }

extern "C" void fn_02561e70(void*) {}

extern "C" int fn_02561e80(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

extern "C" void* fn_02561e88(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02561ea8(void*, const void*) { return false; }

extern "C" void fn_02561eb0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b9e0, data_1048b9e4, data_100e02c8, Token,
                            data_10485ed8, data_10486e88, data_100e02b8, Token, data_10485ed0,
                            data_10486d38, data_100e02a8);

extern "C" bool fn_02561ebc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
