#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02618fc8(void* p) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02616778(void*, const void*);

extern "C" unsigned char data_100f7c8c[];

extern "C" void* fn_02618fd0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(68);
        if (!storage)
            return storage;
    }
    fn_02616778(storage, arg);
    *(const void**)((char*)storage + 12) = data_100f7c8c;
    return storage;
}

extern "C" void fn_0261681c(void* object, unsigned flags);

extern "C" void fn_02619034(void* object, unsigned flags) {
    teardown::destroy<fn_0261681c, 0, 0>(object, flags);
}

extern "C" unsigned data_104d6bbc;

extern "C" float data_104d6bc0;

extern "C" float data_104d6bc4;

extern "C" unsigned data_104d6bc8;

extern "C" const float data_100f7c84;

extern "C" const float data_100f7c88;

extern "C" void fn_0261909c() {
    data_104d6bbc = 0;
    data_104d6bc0 = data_100f7c84;
    data_104d6bc4 = data_100f7c88;
    data_104d6bc8 = 0x8004efu;
}

extern "C" bool fn_026190dc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026190e8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026190f4(void*) { return false; }

extern "C" bool fn_026190fc(void*) { return false; }

extern "C" bool fn_02619104(void* p) { return true; }

extern "C" bool fn_0261910c(void* p) { return false; }

extern "C" bool fn_02619114(void* p) { return false; }

extern "C" bool fn_0261911c(void*) { return true; }

extern "C" void fn_02619124(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02619134(const void* object) {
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

extern "C" void* fn_0261913c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0261915c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02619164(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048bfcc, data_1048bfd0, data_100f7c74, Pointer,
                            data_1048bfac, data_1048bfb0, data_100f7c64, Pointer, data_10485ed8,
                            data_10486e88, data_100f7c54, Pointer, data_10485ed0, data_10486d38,
                            data_100f7c44);

extern "C" bool fn_02619170(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
