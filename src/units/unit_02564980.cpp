#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100e0f00[];

extern "C" void* fn_02564670(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_100e0f00;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025646e0(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02564734(void*, void*) { return true; }

extern "C" void fn_02564908(void*) {}

extern "C" unsigned char data_100e0edc[];

extern "C" unsigned char data_100e0ee4[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_0256490c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100e0edc;
        fn_030e9be0(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100e0ee4;
    }
    fn_030e9d18(self, (char*)self + 36, &key);
}

extern "C" unsigned data_104d0df8;

extern "C" float data_104d0dfc;

extern "C" float data_104d0e00;

extern "C" unsigned data_104d0e04;

extern "C" const float data_100e0ef8;

extern "C" const float data_100e0efc;

extern "C" void fn_02564980() {
    data_104d0df8 = 0;
    data_104d0dfc = data_100e0ef8;
    data_104d0e00 = data_100e0efc;
    data_104d0e04 = 0x8004efu;
}

extern "C" bool fn_025649c0(void*) { return false; }

extern "C" bool fn_025649c8(void*) { return false; }

extern "C" bool fn_025649d0(void* p) { return true; }

extern "C" bool fn_025649d8(void* p) { return false; }

extern "C" bool fn_025649e0(void* p) { return false; }

extern "C" bool fn_025649e8(void*) { return true; }

extern "C" void fn_025649f0(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02564a00(const void* object) {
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
    unsigned char storage[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_02564a08(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02564a28(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02564a30(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ba20, data_1048ba24, data_100e0eb0, Token,
                            data_10485ed8, data_10486e88, data_100e0ea0, Token, data_10485ed0,
                            data_10486d38, data_100e0e90);

extern "C" bool fn_02564a3c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
