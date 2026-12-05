#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100da49c[];

extern "C" void* fn_02540e0c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_100da49c;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02540e7c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02540ed0(void* p) { return true; }

extern "C" unsigned char data_100da46c[];

extern "C" unsigned char data_100da480[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_02541120(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100da46c;
        fn_030e9d18(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100da480;
    }
    fn_030e9d18(self, (char*)self + 36, &key);
}

extern "C" unsigned data_104cfefc;

extern "C" float data_104cff00;

extern "C" float data_104cff04;

extern "C" unsigned data_104cff08;

extern "C" const float data_100da494;

extern "C" const float data_100da498;

extern "C" void fn_02541194() {
    data_104cfefc = 0;
    data_104cff00 = data_100da494;
    data_104cff04 = data_100da498;
    data_104cff08 = 0x8004efu;
}

extern "C" bool fn_025411d4(void* p) { return false; }

extern "C" bool fn_025411dc(void* p) { return false; }

extern "C" bool fn_025411e4(void* p) { return true; }

extern "C" bool fn_025411ec(void* p) { return false; }

extern "C" bool fn_025411f4(void* p) { return false; }

extern "C" bool fn_025411fc(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02541214(const void* object) {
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

extern "C" void* fn_0254121c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0254123c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02541244(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b7d4, data_1048b7d8, data_100da424, Token,
                            data_10485ed8, data_10486e88, data_100da414, Token, data_10485ed0,
                            data_10486d38, data_100da404);

extern "C" bool fn_02541250(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
