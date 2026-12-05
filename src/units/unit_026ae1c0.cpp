#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025c19fc(void*, const void*);

extern "C" unsigned char data_1010e8f0[];

extern "C" const float data_1010e780;

extern "C" void* fn_026ac90c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(724);
        if (!storage)
            return storage;
    }
    fn_025c19fc(storage, arg);
    *(const void**)((char*)storage + 12) = data_1010e8f0;
    {
        char* m1 = (char*)storage + 676;
        if (!m1)
            m1 = (char*)fn_0308e578(28);
        if (m1) {
            *(unsigned*)(m1) = 0;
            *(unsigned*)(m1 + 4) = 0;
            *(unsigned*)(m1 + 8) = 0;
            *(unsigned*)(m1 + 12) = 0;
            *(unsigned*)(m1 + 16) = 0;
            *(unsigned*)(m1 + 20) = 0;
            *(unsigned*)(m1 + 24) = 0;
        }
    }
    *(unsigned*)((char*)storage + 704) = 0;
    *(unsigned char*)((char*)storage + 708) = 0;
    {
        char* m2 = (char*)storage + 712;
        if (!m2)
            m2 = (char*)fn_0308e578(12);
        if (m2) {
            *(float*)(m2) = data_1010e780;
            *(unsigned*)(m2 + 4) = 0;
            *(unsigned*)(m2 + 8) = 0;
        }
    }
    return storage;
}

extern "C" void fn_025c21d0(void* object, unsigned flags);

extern "C" void fn_026ac9dc(void* object, unsigned flags) {
    teardown::destroy<fn_025c21d0, 0, 0>(object, flags);
}

typedef unsigned char u8;

namespace {
struct Owner {
    void* entity;
    unsigned char padding_4[0x2A8];
    u8* enabled;
};
} // namespace

extern "C" void fn_0344bafc(void*);

extern "C" void* fn_037966a8(void*);

extern "C" void fn_026ada28(void* object) {
    Owner* owner = (Owner*)object;
    void* target = fn_037966a8(owner->entity);
    if (target != 0 && *owner->enabled != 0) {
        fn_0344bafc(target);
    }
}

extern "C" void* const data_1010e6e8[];

extern "C" void* fn_026ae1ac(void* p, int index) { return data_1010e6e8[index]; }

extern "C" bool fn_026ae4f4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026ae500(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026ae50c(void* p) { return false; }

extern "C" bool fn_026ae514(void* p) { return false; }

extern "C" bool fn_026ae51c(void* p) { return true; }

extern "C" bool fn_026ae524(void* p) { return false; }

extern "C" bool fn_026ae52c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_026ae544(const void* object) {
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

extern "C" void* fn_026ae54c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026ae56c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026ae574(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_026ae580(void* p) { return true; }

extern "C" bool fn_026ae588(void* p) { return false; }

extern "C" bool fn_026ae594(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c57c, data_1048c580, data_1010e730, Pointer,
                            data_1048b490, data_1048b494, data_1010e710, Pointer, data_10485ed8,
                            data_10486e88, data_1010e700, Pointer, data_10485ed0, data_10486d38,
                            data_1010e6f0);

extern "C" bool fn_026ae59c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
