#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100da2f4[];

extern "C" void* fn_025408a4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_100da2f4;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02540910(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02540964(void*, void*) { return true; }

extern "C" void fn_02540b30(void*) {}

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" unsigned char data_100da2d8[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02540b34(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100da2d8;
    }
    fn_030e9d18(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104cfeec;

extern "C" float data_104cfef0;

extern "C" float data_104cfef4;

extern "C" unsigned data_104cfef8;

extern "C" const float data_100da2ec;

extern "C" const float data_100da2f0;

extern "C" void fn_02540b74() {
    data_104cfeec = 0;
    data_104cfef0 = data_100da2ec;
    data_104cfef4 = data_100da2f0;
    data_104cfef8 = 0x8004efu;
}

extern "C" bool fn_02540bb4(void*) { return false; }

extern "C" bool fn_02540bbc(void*) { return false; }

extern "C" bool fn_02540bc4(void* p) { return true; }

extern "C" bool fn_02540bcc(void* p) { return false; }

extern "C" bool fn_02540bd4(void* p) { return false; }

extern "C" bool fn_02540bdc(void*) { return true; }

extern "C" void fn_02540be4(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02540bf4(const void* object) {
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

extern "C" void* fn_02540bfc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02540c1c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02540c24(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b7e4, data_1048b7e8, data_100da290, Token,
                            data_10485ed8, data_10486e88, data_100da280, Token, data_10485ed0,
                            data_10486d38, data_100da270);

extern "C" bool fn_02540c30(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
