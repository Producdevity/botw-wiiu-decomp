#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_101375d0[];

extern "C" void* fn_027ea050(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_101375d0;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_027ea0bc(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_027ea110(void*, void*) { return true; }

extern "C" void fn_027ea208(void*) {}

extern "C" void fn_030ea164(void*, void*, void*);

extern "C" unsigned char data_101375ac[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_027ea20c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101375ac;
    }
    fn_030ea164(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104e6358;

extern "C" float data_104e635c;

extern "C" float data_104e6360;

extern "C" unsigned data_104e6364;

extern "C" const float data_101375c8;

extern "C" const float data_101375cc;

extern "C" void fn_027ea24c() {
    data_104e6358 = 0;
    data_104e635c = data_101375c8;
    data_104e6360 = data_101375cc;
    data_104e6364 = 0x8004efu;
}

extern "C" bool fn_027ea28c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027ea298(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027ea2a4(void*) { return false; }

extern "C" bool fn_027ea2ac(void*) { return false; }

extern "C" bool fn_027ea2b4(void* p) { return true; }

extern "C" bool fn_027ea2bc(void* p) { return false; }

extern "C" bool fn_027ea2c4(void* p) { return false; }

extern "C" bool fn_027ea2cc(void*) { return true; }

extern "C" void fn_027ea2d4(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_027ea2e4(const void* object) {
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

extern "C" void* fn_027ea2ec(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027ea30c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027ea314(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d050, data_1048d054, data_1013754c, Token,
                            data_10485ed8, data_10486e88, data_1013753c, Token, data_10485ed0,
                            data_10486d38, data_1013752c);

extern "C" bool fn_027ea320(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
