#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_027fe7bc(void*, const void*);

extern "C" unsigned char data_10141158[];

extern "C" void* fn_02832bbc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_027fe7bc(storage, a);
    *(const void**)((char*)storage + 12) = data_10141158;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_027fe828(void* object, unsigned flags);

extern "C" void fn_02832c28(void* object, unsigned flags) {
    teardown::destroy<fn_027fe828, 0, 0>(object, flags);
}

extern "C" unsigned data_104e89d8;

extern "C" float data_104e89dc;

extern "C" float data_104e89e0;

extern "C" unsigned data_104e89e4;

extern "C" const float data_10141150;

extern "C" const float data_10141154;

extern "C" void fn_02832f10() {
    data_104e89d8 = 0;
    data_104e89dc = data_10141150;
    data_104e89e0 = data_10141154;
    data_104e89e4 = 0x8004efu;
}

extern "C" bool fn_02832f50(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02832f94(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02832fa0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02832fac(void*) { return false; }

extern "C" bool fn_02832fb4(void*) { return false; }

extern "C" bool fn_02832fbc(void* p) { return true; }

extern "C" bool fn_02832fc4(void* p) { return false; }

extern "C" bool fn_02832fcc(void* p) { return false; }

extern "C" bool fn_02832fd4(void*) { return true; }

extern "C" void fn_02832fdc(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0283317c(const void* object) {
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

extern "C" void* fn_02833184(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028331a4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028331ac(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d4b4, data_1048d4b8, data_101410fc, Pointer,
                            data_1048d0d8, data_1048d0dc, data_101410ec, Pointer, data_10485ed8,
                            data_10486e88, data_101410dc, Pointer, data_10485ed0, data_10486d38,
                            data_101410cc);

extern "C" bool fn_028331b8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
