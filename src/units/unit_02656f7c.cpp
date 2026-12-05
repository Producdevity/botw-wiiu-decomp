#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_101013b8[];

extern "C" void* fn_02656da8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_101013b8;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02656e14(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02656e68(void*, void*) { return true; }

extern "C" void fn_02656f38(void*) {}

extern "C" unsigned char data_101013a0[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

extern "C" void fn_02656f3c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101013a0;
    }
    fn_030e9ff4(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104d9a84;

extern "C" float data_104d9a88;

extern "C" float data_104d9a8c;

extern "C" unsigned data_104d9a90;

extern "C" const float data_101013b0;

extern "C" const float data_101013b4;

extern "C" void fn_02656f7c() {
    data_104d9a84 = 0;
    data_104d9a88 = data_101013b0;
    data_104d9a8c = data_101013b4;
    data_104d9a90 = 0x8004efu;
}

extern "C" bool fn_02656fbc(void*) { return false; }

extern "C" bool fn_02656fc4(void*) { return false; }

extern "C" bool fn_02656fcc(void* p) { return true; }

extern "C" bool fn_02656fd4(void* p) { return false; }

extern "C" bool fn_02656fdc(void* p) { return false; }

extern "C" bool fn_02656fe4(void*) { return true; }

extern "C" void fn_02656fec(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02656ffc(const void* object) {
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

extern "C" void* fn_02657004(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02657024(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0265702c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c210, data_1048c214, data_10101370, Token,
                            data_10485ed8, data_10486e88, data_10101360, Token, data_10485ed0,
                            data_10486d38, data_10101350);

extern "C" bool fn_02657038(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
