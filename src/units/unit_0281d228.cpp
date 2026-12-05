#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0281cfcc(const unsigned char*) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1013e38c[];

extern "C" void* fn_0281cfd8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_1013e38c;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0281d044(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0281d098(void*, void*) { return true; }

extern "C" void fn_0281d1e4(void*) {}

extern "C" void fn_030ea23c(void*, void*, void*);

extern "C" unsigned char data_1013e368[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0281d1e8(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1013e368;
    }
    fn_030ea23c(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104e7f28;

extern "C" float data_104e7f2c;

extern "C" float data_104e7f30;

extern "C" unsigned data_104e7f34;

extern "C" const float data_1013e384;

extern "C" const float data_1013e388;

extern "C" void fn_0281d228() {
    data_104e7f28 = 0;
    data_104e7f2c = data_1013e384;
    data_104e7f30 = data_1013e388;
    data_104e7f34 = 0x8004efu;
}

extern "C" bool fn_0281d268(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0281d274(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0281d280(void*) { return false; }

extern "C" bool fn_0281d288(void*) { return false; }

extern "C" bool fn_0281d290(void* p) { return true; }

extern "C" bool fn_0281d298(void* p) { return false; }

extern "C" bool fn_0281d2a0(void* p) { return false; }

extern "C" bool fn_0281d2a8(void*) { return true; }

extern "C" void fn_0281d2b0(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0281d2c0(const void* object) {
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

extern "C" void* fn_0281d2c8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0281d2e8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0281d2f0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d360, data_1048d364, data_1013e338, Token,
                            data_10485ed8, data_10486e88, data_1013e328, Token, data_10485ed0,
                            data_10486d38, data_1013e318);

extern "C" bool fn_0281d2fc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
