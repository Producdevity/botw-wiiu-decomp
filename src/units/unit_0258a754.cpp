#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100e6720[];

extern "C" void* fn_0258a4a0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_100e6720;
    *(unsigned char*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" int fn_0258a510() { return 1; }

extern "C" void fn_0258a518(void*);

extern "C" void fn_0258a528(void);

extern "C" int fn_0339a0d0(void*);

namespace {
struct Object {
    void* owner;
    unsigned char padding_4[0x1C];
    char value_20;
};
} // namespace

extern "C" void fn_0258a538(void* self) {
    void* owner = ((Object*)self)->owner;
    ((Object*)self)->value_20 = 0;
    int active = fn_0339a0d0(owner);
    void* target = self;
    if (active != 0) {
        fn_0258a518(target);
        return;
    }
    fn_0258a528();
}

extern "C" unsigned char data_100e6708[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_0258a714(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100e6708;
    }
    fn_030e9d18(self, (char*)self + 36, &key);
}

extern "C" unsigned data_104d2a44;

extern "C" float data_104d2a48;

extern "C" float data_104d2a4c;

extern "C" unsigned data_104d2a50;

extern "C" const float data_100e6718;

extern "C" const float data_100e671c;

extern "C" void fn_0258a754() {
    data_104d2a44 = 0;
    data_104d2a48 = data_100e6718;
    data_104d2a4c = data_100e671c;
    data_104d2a50 = 0x8004efu;
}

extern "C" bool fn_0258a794(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0258a7a0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0258a7ac(void*) { return false; }

extern "C" bool fn_0258a7b4(void*) { return false; }

extern "C" bool fn_0258a7bc(void* p) { return true; }

extern "C" bool fn_0258a7c4(void* p) { return false; }

extern "C" bool fn_0258a7cc(void* p) { return false; }

extern "C" bool fn_0258a7d4(void*) { return true; }

extern "C" void fn_0258a7dc(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0258a7ec(const void* object) {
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

extern "C" void* fn_0258a7f4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0258a814(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0258a81c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bb98, data_1048bb9c, data_100e66d8, Token,
                            data_10485ed8, data_10486e88, data_100e66c8, Token, data_10485ed0,
                            data_10486d38, data_100e66b8);

extern "C" bool fn_0258a828(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
