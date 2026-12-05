#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_028a4abc(void*, const void*);

extern "C" unsigned char data_100e73d8[];

extern "C" void* fn_0258d6ec(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(132);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_028a4abc(storage, a);
    *(const void**)((char*)storage + 12) = data_100e73d8;
    *(unsigned*)((char*)storage + 128) = 0;
    return storage;
}

extern "C" bool fn_0258d758(void*, void*) { return true; }

extern "C" void fn_0258d8bc(void*) {}

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" unsigned char data_100e73c4[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0258d8c0(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100e73c4;
    }
    fn_030e9be0(self, (char*)self + 128, &key);
}

extern "C" unsigned data_104d2c14;

extern "C" float data_104d2c18;

extern "C" float data_104d2c1c;

extern "C" unsigned data_104d2c20;

extern "C" const float data_100e73d0;

extern "C" const float data_100e73d4;

extern "C" void fn_0258d900() {
    data_104d2c14 = 0;
    data_104d2c18 = data_100e73d0;
    data_104d2c1c = data_100e73d4;
    data_104d2c20 = 0x8004efu;
}

extern "C" bool fn_0258d940(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0258d94c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0258d958(void*) { return false; }

extern "C" bool fn_0258d960(void*) { return false; }

extern "C" bool fn_0258d968(void* p) { return true; }

extern "C" bool fn_0258d970(void* p) { return false; }

extern "C" bool fn_0258d978(void*) { return true; }

extern "C" void fn_0258d980(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0258d990(const void* object) {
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

extern "C" void* fn_0258d998(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0258d9b8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0258d9c0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048bbf8, data_1048bbfc, data_100e73b0, Pointer,
                            data_1048b260, data_1048b25c, data_100e73a0, Pointer, data_10485ed8,
                            data_10486e88, data_100e7390, Pointer, data_10485ed0, data_10486d38,
                            data_100e7380);

extern "C" bool fn_0258d9d0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
