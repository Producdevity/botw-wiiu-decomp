#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025c19fc(void*, const void*);

extern "C" unsigned char data_101534f4[];

extern "C" void* fn_028a2a70(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(676);
        if (!storage)
            return storage;
    }
    fn_025c19fc(storage, arg);
    *(const void**)((char*)storage + 12) = data_101534f4;
    return storage;
}

extern "C" void fn_025c21d0(void* object, unsigned flags);

extern "C" void fn_028a2ad4(void* object, unsigned flags) {
    teardown::destroy<fn_025c21d0, 0, 0>(object, flags);
}

extern "C" unsigned data_104eca1c;

extern "C" float data_104eca20;

extern "C" float data_104eca24;

extern "C" unsigned data_104eca28;

extern "C" const float data_101534ec;

extern "C" const float data_101534f0;

extern "C" void fn_028a2b3c() {
    data_104eca1c = 0;
    data_104eca20 = data_101534ec;
    data_104eca24 = data_101534f0;
    data_104eca28 = 0x8004efu;
}

extern "C" bool fn_028a2b7c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028a2b88(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028a2b94(void*) { return false; }

extern "C" bool fn_028a2b9c(void*) { return false; }

extern "C" bool fn_028a2ba4(void* p) { return true; }

extern "C" bool fn_028a2bac(void* p) { return false; }

extern "C" bool fn_028a2bb4(void*) { return true; }

extern "C" void fn_028a2bbc(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_028a2bcc(const void* object) {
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

extern "C" void* fn_028a2bd4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028a2bf4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028a2bfc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_028a2c08(void* p) { return true; }

extern "C" int fn_028a2c10(void* p) { return 9; }

extern "C" bool fn_028a2c18(void* p) { return false; }

extern "C" bool fn_028a2c24(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048da70, data_1048da74, data_101534dc, Pointer,
                            data_1048b490, data_1048b494, data_101534cc, Pointer, data_10485ed8,
                            data_10486e88, data_101534bc, Pointer, data_10485ed0, data_10486d38,
                            data_101534ac);

extern "C" bool fn_028a2c2c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
