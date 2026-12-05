#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_028963d4(void*, const void*);

extern "C" unsigned char data_101502a0[];

extern "C" void* fn_02893374(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(44);
        if (!storage)
            return storage;
    }
    fn_028963d4(storage, arg);
    *(const void**)((char*)storage + 12) = data_101502a0;
    return storage;
}

extern "C" void fn_02896460(void* object, unsigned flags);

extern "C" void fn_028933d8(void* object, unsigned flags) {
    teardown::destroy<fn_02896460, 0, 0>(object, flags);
}

extern "C" unsigned data_104ec2b4;

extern "C" float data_104ec2b8;

extern "C" float data_104ec2bc;

extern "C" unsigned data_104ec2c0;

extern "C" const float data_10150298;

extern "C" const float data_1015029c;

extern "C" void fn_02893488() {
    data_104ec2b4 = 0;
    data_104ec2b8 = data_10150298;
    data_104ec2bc = data_1015029c;
    data_104ec2c0 = 0x8004efu;
}

extern "C" bool fn_028934c8(void*) { return false; }

extern "C" bool fn_028934d0(void*) { return false; }

extern "C" bool fn_028934d8(void* p) { return true; }

extern "C" bool fn_028934e0(void* p) { return false; }

extern "C" bool fn_028934e8(void* p) { return false; }

extern "C" bool fn_028934f0(void*) { return true; }

extern "C" void fn_028934f8(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_028934fc(const void* object) {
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

extern "C" void* fn_02893504(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02893524(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0289352c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d968, data_1048d96c, data_10150288, Pointer,
                            data_1048d958, data_1048d95c, data_10150278, Pointer, data_10485ed8,
                            data_10486e88, data_10150268, Pointer, data_10485ed0, data_10486d38,
                            data_10150258);

extern "C" bool fn_0289360c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
