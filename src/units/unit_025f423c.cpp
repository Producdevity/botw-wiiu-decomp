#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025906d0(void*, const void*);

extern "C" unsigned char data_100f24d0[];

extern "C" void* fn_025f37b0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(52);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_025906d0(storage, a);
    *(const void**)((char*)storage + 12) = data_100f24d0;
    *(unsigned*)((char*)storage + 44) = 0;
    *(unsigned*)((char*)storage + 48) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025f3820(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" unsigned char data_100f24a4[];

extern "C" unsigned char data_100f24b8[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02590840(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_025f41c0(void* self) {
    SafeString key;
    if (true) {
        fn_02590840(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100f24a4;
        fn_030e9be0(self, (char*)self + 44, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100f24b8;
    }
    fn_030e9be0(self, (char*)self + 48, &key);
}

extern "C" bool fn_025f439c(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_025f43a8(void*) { return false; }

extern "C" bool fn_025f43b0(void*) { return false; }

extern "C" bool fn_025f43b8(void* p) { return true; }

extern "C" bool fn_025f43c0(void*, void*) { return true; }

extern "C" void fn_025f43c8(void*) {}

extern "C" bool fn_025f43cc(void* p) { return false; }

extern "C" bool fn_025f43d4(void* p) { return false; }

extern "C" bool fn_025f43dc(void*) { return true; }

extern "C" void fn_025f43e4(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_025f43f4(const void* object) {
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

extern "C" void* fn_025f43fc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025f441c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025f4424(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048be48, data_1048be44, data_100f2410, Pointer,
                            data_1048bc20, data_1048bc24, data_100f2400, Pointer, data_10485ed8,
                            data_10486e88, data_100f23f0, Pointer, data_10485ed0, data_10486d38,
                            data_100f23e0);

extern "C" bool fn_025f4430(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
