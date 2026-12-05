#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned fn_0258c380(void* p) { return *(unsigned*)((char*)p + 92); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0252deac(void*, const void*);

extern "C" unsigned char data_100e6f90[];

extern "C" void* fn_0258c388(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(100);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0252deac(storage, a);
    *(const void**)((char*)storage + 12) = data_100e6f90;
    *(unsigned*)((char*)storage + 96) = 0;
    return storage;
}

extern "C" void fn_0252dfa4(void* object, unsigned flags);

extern "C" void fn_0258c3f4(void* object, unsigned flags) {
    teardown::destroy<fn_0252dfa4, 0, 0>(object, flags);
}

extern "C" unsigned data_104d2ab4;

extern "C" float data_104d2ab8;

extern "C" float data_104d2abc;

extern "C" unsigned data_104d2ac0;

extern "C" const float data_100e6f88;

extern "C" const float data_100e6f8c;

extern "C" void fn_0258c5c4() {
    data_104d2ab4 = 0;
    data_104d2ab8 = data_100e6f88;
    data_104d2abc = data_100e6f8c;
    data_104d2ac0 = 0x8004efu;
}

extern "C" bool fn_0258c604(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_0258c648(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0258c654(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0258c660(void*) { return false; }

extern "C" bool fn_0258c668(void*) { return false; }

extern "C" bool fn_0258c670(void* p) { return true; }

extern "C" bool fn_0258c678(void* p) { return false; }

extern "C" bool fn_0258c680(void* p) { return false; }

extern "C" bool fn_0258c688(void*) { return true; }

extern "C" void fn_0258c690(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0258c830(const void* object) {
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

extern "C" void* fn_0258c838(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0258c858(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0258c860(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_0258c86c(void* p) { return (char*)p + 68; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048bbe8, data_1048bbec, data_100e6f6c, Pointer,
                            data_1048b6fc, data_1048b700, data_100e6f5c, Pointer, data_10485ed8,
                            data_10486e88, data_100e6f4c, Pointer, data_10485ed0, data_10486d38,
                            data_100e6f3c);

extern "C" bool fn_0258c878(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
