#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02898410(void*, const void*);

extern "C" unsigned char data_100cd5d0[];

extern "C" void* fn_024ea528(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(44);
        if (!storage)
            return storage;
    }
    fn_02898410(storage, arg);
    *(const void**)((char*)storage + 12) = data_100cd5d0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_024ea58c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_024ea5e0(void*, void*) { return true; }

extern "C" void fn_024ea6b8(void*) {}

extern "C" unsigned data_104cc8c0;

extern "C" float data_104cc8c4;

extern "C" float data_104cc8c8;

extern "C" unsigned data_104cc8cc;

extern "C" const float data_100cd5c8;

extern "C" const float data_100cd5cc;

extern "C" void fn_024ea6c0() {
    data_104cc8c0 = 0;
    data_104cc8c4 = data_100cd5c8;
    data_104cc8c8 = data_100cd5cc;
    data_104cc8cc = 0x8004efu;
}

extern "C" bool fn_024ea700(void*) { return false; }

extern "C" bool fn_024ea708(void*) { return false; }

extern "C" bool fn_024ea710(void* p) { return true; }

extern "C" bool fn_024ea718(void* p) { return false; }

extern "C" bool fn_024ea720(void* p) { return false; }

extern "C" bool fn_024ea728(void*) { return true; }

extern "C" void fn_024ea730(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_024ea734(const void* object) {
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

extern "C" void* fn_024ea73c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_024ea75c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024ea764(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_024ea85c(void* p) { return false; }

extern "C" bool fn_024ea864(void* p) { return false; }

extern "C" bool fn_024ea86c(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b400, data_1048b404, data_100cd594, Pointer,
                            data_1048b1b4, data_1048b1b8, data_100cd584, Pointer, data_10485ed8,
                            data_10486e88, data_100cd574, Pointer, data_10485ed0, data_10486d38,
                            data_100cd564);

extern "C" bool fn_024ea874(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
