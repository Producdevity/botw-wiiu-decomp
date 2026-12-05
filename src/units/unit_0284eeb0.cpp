#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02851ab8(void*, const void*);

extern "C" unsigned char data_10145c50[];

extern "C" void* fn_0284ecf0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(68);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02851ab8(storage, a);
    *(const void**)((char*)storage + 12) = data_10145c50;
    *(unsigned*)((char*)storage + 60) = 0;
    *(unsigned*)((char*)storage + 64) = 0;
    return storage;
}

extern "C" void fn_02851b44(void* object, unsigned flags);

extern "C" void fn_0284ed60(void* object, unsigned flags) {
    teardown::destroy<fn_02851b44, 0, 0>(object, flags);
}

extern "C" unsigned char data_10145c38[];

extern "C" unsigned char data_10145c40[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02851b98(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_0284edc4(void* self) {
    SafeString key;
    if (true) {
        fn_02851b98(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10145c38;
        fn_030e9be0(self, (char*)self + 60, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10145c40;
    }
    fn_030e9be0(self, (char*)self + 64, &key);
}

extern "C" unsigned data_104e9518;

extern "C" float data_104e951c;

extern "C" float data_104e9520;

extern "C" unsigned data_104e9524;

extern "C" const float data_10145c48;

extern "C" const float data_10145c4c;

extern "C" void fn_0284eeb0() {
    data_104e9518 = 0;
    data_104e951c = data_10145c48;
    data_104e9520 = data_10145c4c;
    data_104e9524 = 0x8004efu;
}

extern "C" bool fn_0284eef0(void*) { return false; }

extern "C" bool fn_0284eef8(void*) { return false; }

extern "C" bool fn_0284ef00(void* p) { return true; }

extern "C" bool fn_0284ef08(void* p) { return false; }

extern "C" bool fn_0284ef10(void* p) { return false; }

extern "C" bool fn_0284ef18(void*) { return true; }

extern "C" void fn_0284ef20(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0284ef30(const void* object) {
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

extern "C" void* fn_0284ef38(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0284ef58(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0284ef60(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048d668, data_1048d66c, data_10145c28, Pointer,
                            data_1048b250, data_1048b24c, data_10145c18, Pointer, data_1048b248,
                            data_1048b244, data_10145c08, Token, data_10485ed8, data_10486e88,
                            data_10145bf8, Token, data_10485ed0, data_10486d38, data_10145be8);

extern "C" bool fn_0284f034(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
