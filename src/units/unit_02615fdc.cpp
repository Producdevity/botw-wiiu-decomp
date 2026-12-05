#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02616778(void*, const void*);

extern "C" unsigned char data_100f74d4[];

extern "C" void* fn_02615f10(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(68);
        if (!storage)
            return storage;
    }
    fn_02616778(storage, arg);
    *(const void**)((char*)storage + 12) = data_100f74d4;
    return storage;
}

extern "C" void fn_0261681c(void* object, unsigned flags);

extern "C" void fn_02615f74(void* object, unsigned flags) {
    teardown::destroy<fn_0261681c, 0, 0>(object, flags);
}

extern "C" unsigned data_104d6b74;

extern "C" float data_104d6b78;

extern "C" float data_104d6b7c;

extern "C" unsigned data_104d6b80;

extern "C" const float data_100f74cc;

extern "C" const float data_100f74d0;

extern "C" void fn_02615fdc() {
    data_104d6b74 = 0;
    data_104d6b78 = data_100f74cc;
    data_104d6b7c = data_100f74d0;
    data_104d6b80 = 0x8004efu;
}

extern "C" bool fn_0261601c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02616028(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02616034(void*) { return false; }

extern "C" bool fn_0261603c(void*) { return false; }

extern "C" bool fn_02616044(void* p) { return true; }

extern "C" bool fn_0261604c(void* p) { return false; }

extern "C" bool fn_02616054(void* p) { return false; }

extern "C" bool fn_0261605c(void*) { return true; }

extern "C" void fn_02616064(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02616074(const void* object) {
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

extern "C" void* fn_0261607c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0261609c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026160a4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048bfb4, data_1048bfb8, data_100f74bc, Pointer,
                            data_1048bfac, data_1048bfb0, data_100f74ac, Pointer, data_10485ed8,
                            data_10486e88, data_100f749c, Pointer, data_10485ed0, data_10486d38,
                            data_100f748c);

extern "C" bool fn_026160b0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
