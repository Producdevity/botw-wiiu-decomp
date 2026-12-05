#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_101307ac[];

extern "C" void* fn_027b5a70(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_101307ac;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_027b5adc(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_027b5b30(void*, void*) { return true; }

extern "C" void fn_027b5fac(void*) {}

extern "C" unsigned data_104e4f54;

extern "C" float data_104e4f58;

extern "C" float data_104e4f5c;

extern "C" unsigned data_104e4f60;

extern "C" const float data_101307a4;

extern "C" const float data_101307a8;

extern "C" void fn_027b6118() {
    data_104e4f54 = 0;
    data_104e4f58 = data_101307a4;
    data_104e4f5c = data_101307a8;
    data_104e4f60 = 0x8004efu;
}

extern "C" bool fn_027b6158(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_027b62a8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027b62b4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027b62c0(void*) { return false; }

extern "C" bool fn_027b62c8(void*) { return false; }

extern "C" bool fn_027b62d0(void* p) { return true; }

extern "C" bool fn_027b62d8(void* p) { return false; }

extern "C" bool fn_027b62e0(void* p) { return false; }

extern "C" bool fn_027b62e8(void*) { return true; }

extern "C" void fn_027b62f0(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_027b6490(const void* object) {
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

extern "C" void* fn_027b6498(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027b64b8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027b64c0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ce98, data_1048ce9c, data_101306f4, Token,
                            data_10485ed8, data_10486e88, data_101306e4, Token, data_10485ed0,
                            data_10486d38, data_101306d4);

extern "C" bool fn_027b64cc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
