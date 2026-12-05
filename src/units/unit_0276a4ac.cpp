#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0276a1cc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10129130[];

extern "C" void* fn_0276a220(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_10129130;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_0276a28c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0276a2e0(void*, void*) { return true; }

extern "C" void fn_0276a468(void*) {}

extern "C" unsigned char data_10129118[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

extern "C" void fn_0276a46c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10129118;
    }
    fn_030e9ff4(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104e36ec;

extern "C" float data_104e36f0;

extern "C" float data_104e36f4;

extern "C" unsigned data_104e36f8;

extern "C" const float data_10129128;

extern "C" const float data_1012912c;

extern "C" void fn_0276a4ac() {
    data_104e36ec = 0;
    data_104e36f0 = data_10129128;
    data_104e36f4 = data_1012912c;
    data_104e36f8 = 0x8004efu;
}

extern "C" bool fn_0276a4ec(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0276a4f8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0276a504(void*) { return false; }

extern "C" bool fn_0276a50c(void*) { return false; }

extern "C" bool fn_0276a514(void* p) { return true; }

extern "C" bool fn_0276a51c(void* p) { return false; }

extern "C" bool fn_0276a524(void* p) { return false; }

extern "C" bool fn_0276a52c(void*) { return true; }

extern "C" void fn_0276a534(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0276a544(const void* object) {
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

extern "C" void* fn_0276a54c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0276a56c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0276a574(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ccbc, data_1048ccc0, data_101290e8, Token,
                            data_10485ed8, data_10486e88, data_101290d8, Token, data_10485ed0,
                            data_10486d38, data_101290c8);

extern "C" bool fn_0276a580(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
