#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10135b60[];

extern "C" void* fn_027e3d40(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_10135b60;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_027e3da4(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_027e3df8(void*, void*) { return true; }

extern "C" void fn_027e3e6c(void*) {}

extern "C" unsigned data_104e5a40;

extern "C" float data_104e5a44;

extern "C" float data_104e5a48;

extern "C" unsigned data_104e5a4c;

extern "C" const float data_10135b58;

extern "C" const float data_10135b5c;

extern "C" void fn_027e3e74() {
    data_104e5a40 = 0;
    data_104e5a44 = data_10135b58;
    data_104e5a48 = data_10135b5c;
    data_104e5a4c = 0x8004efu;
}

extern "C" bool fn_027e3eb4(void*) { return false; }

extern "C" bool fn_027e3ebc(void*) { return false; }

extern "C" bool fn_027e3ec4(void* p) { return true; }

extern "C" bool fn_027e3ecc(void* p) { return false; }

extern "C" bool fn_027e3ed4(void* p) { return false; }

extern "C" bool fn_027e3edc(void*) { return true; }

extern "C" void fn_027e3ee4(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_027e3ef4(const void* object) {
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

extern "C" void* fn_027e3efc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027e3f1c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027e3f24(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048cf8c, data_1048cf90, data_10135b2c, Token,
                            data_10485ed8, data_10486e88, data_10135b1c, Token, data_10485ed0,
                            data_10486d38, data_10135b0c);

extern "C" bool fn_027e3f30(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
