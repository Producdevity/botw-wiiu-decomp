#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100d242c[];

extern "C" void* fn_025075f8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(52);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_100d242c;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02507664(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_025076b8(void*, void*) { return true; }

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" unsigned char data_100d241c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02507804(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100d241c;
    }
    fn_030e9be0(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104ce164;

extern "C" float data_104ce168;

extern "C" float data_104ce16c;

extern "C" unsigned data_104ce170;

extern "C" const float data_100d2424;

extern "C" const float data_100d2428;

extern "C" void fn_02507844() {
    data_104ce164 = 0;
    data_104ce168 = data_100d2424;
    data_104ce16c = data_100d2428;
    data_104ce170 = 0x8004efu;
}

extern "C" bool fn_02507884(void*) { return false; }

extern "C" bool fn_0250788c(void*) { return false; }

extern "C" bool fn_02507894(void* p) { return true; }

extern "C" bool fn_0250789c(void* p) { return false; }

extern "C" bool fn_025078a4(void* p) { return false; }

extern "C" bool fn_025078ac(void*) { return true; }

extern "C" void fn_025078b4(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_025078c4(const void* object) {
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

extern "C" void* fn_025078cc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025078ec(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025078f4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b550, data_1048b554, data_100d2404, Token,
                            data_10485ed8, data_10486e88, data_100d23f4, Token, data_10485ed0,
                            data_10486d38, data_100d23e4);

extern "C" bool fn_02507900(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
