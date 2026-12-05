#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100f6300[];

extern "C" void* fn_0260aa88(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_100f6300;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned char*)((char*)storage + 36) = 1;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0260aafc(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" void* fn_0260ab50(void* object) {
    char* field = (char*)object + 36;
    *(unsigned char*)field = 1;
    return (void*)1;
}

extern "C" void fn_0260abf0(void*) {}

extern "C" unsigned char data_100f62e8[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_0260abf4(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100f62e8;
    }
    fn_030e9d18(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104d6708;

extern "C" float data_104d670c;

extern "C" float data_104d6710;

extern "C" unsigned data_104d6714;

extern "C" const float data_100f62f8;

extern "C" const float data_100f62fc;

extern "C" void fn_0260ac34() {
    data_104d6708 = 0;
    data_104d670c = data_100f62f8;
    data_104d6710 = data_100f62fc;
    data_104d6714 = 0x8004efu;
}

extern "C" bool fn_0260ac74(void*) { return false; }

extern "C" bool fn_0260ac7c(void*) { return false; }

extern "C" bool fn_0260ac84(void* p) { return true; }

extern "C" bool fn_0260ac8c(void* p) { return false; }

extern "C" bool fn_0260ac94(void* p) { return false; }

extern "C" bool fn_0260ac9c(void*) { return true; }

extern "C" void fn_0260aca4(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0260acb4(const void* object) {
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

extern "C" void* fn_0260acbc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0260acdc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0260ace4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bf64, data_1048bf68, data_100f62c0, Token,
                            data_10485ed8, data_10486e88, data_100f62b0, Token, data_10485ed0,
                            data_10486d38, data_100f62a0);

extern "C" bool fn_0260acf0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
