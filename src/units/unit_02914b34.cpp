#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_029128b4(void*, const void*);

extern "C" unsigned char data_10163528[];

extern "C" void* fn_02914734(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_029128b4(storage, a);
    *(const void**)((char*)storage + 12) = data_10163528;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_02912918(void* object, unsigned flags);

extern "C" void fn_029147a4(void* object, unsigned flags) {
    teardown::destroy<fn_02912918, 0, 0>(object, flags);
}

extern "C" unsigned data_104f0ef8;

extern "C" float data_104f0efc;

extern "C" float data_104f0f00;

extern "C" unsigned data_104f0f04;

extern "C" const float data_10163520;

extern "C" const float data_10163524;

extern "C" void fn_02914b34() {
    data_104f0ef8 = 0;
    data_104f0efc = data_10163520;
    data_104f0f00 = data_10163524;
    data_104f0f04 = 0x8004efu;
}

extern "C" bool fn_02914b74(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02914b80(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02914b8c(void*) { return false; }

extern "C" bool fn_02914b94(void*) { return false; }

extern "C" bool fn_02914b9c(void* p) { return true; }

extern "C" bool fn_02914ba4(void* p) { return false; }

extern "C" bool fn_02914bac(void* p) { return false; }

extern "C" bool fn_02914bb4(void*) { return true; }

extern "C" void fn_02914bbc(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02914bcc(const void* object) {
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

extern "C" void* fn_02914bd4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02914bf4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02914bfc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048dda4, data_1048dda8, data_101634ac, Pointer,
                            data_1048dd74, data_1048dd78, data_1016349c, Pointer, data_10485ed8,
                            data_10486e88, data_1016348c, Pointer, data_10485ed0, data_10486d38,
                            data_1016347c);

extern "C" bool fn_02914c0c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
