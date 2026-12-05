#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100de9c0[];

extern "C" void* fn_0255a998(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_100de9c0;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0255aa08(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0255aa5c(void*, void*) { return true; }

extern "C" void fn_0255abc8(void*) {}

extern "C" unsigned char data_100de9a8[];

extern "C" unsigned char data_100de9a0[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_0255abcc(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100de9a8;
        fn_030e9b44(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100de9a0;
    }
    fn_030e9b44(self, (char*)self + 36, &key);
}

extern "C" unsigned data_104d08f0;

extern "C" float data_104d08f4;

extern "C" float data_104d08f8;

extern "C" unsigned data_104d08fc;

extern "C" const float data_100de9b8;

extern "C" const float data_100de9bc;

extern "C" void fn_0255ac40() {
    data_104d08f0 = 0;
    data_104d08f4 = data_100de9b8;
    data_104d08f8 = data_100de9bc;
    data_104d08fc = 0x8004efu;
}

extern "C" bool fn_0255ac80(void*) { return false; }

extern "C" bool fn_0255ac88(void*) { return false; }

extern "C" bool fn_0255ac90(void* p) { return true; }

extern "C" bool fn_0255ac98(void* p) { return false; }

extern "C" bool fn_0255aca0(void* p) { return false; }

extern "C" bool fn_0255aca8(void*) { return true; }

extern "C" void fn_0255acb0(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0255acc0(const void* object) {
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

extern "C" void* fn_0255acc8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0255ace8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0255acf0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b918, data_1048b91c, data_100de97c, Token,
                            data_10485ed8, data_10486e88, data_100de96c, Token, data_10485ed0,
                            data_10486d38, data_100de95c);

extern "C" bool fn_0255acfc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
