#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02d014a8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_02d014fc(void*, void*) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_101de9e8[];

extern "C" void* fn_02d01504(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_101de9e8;
    return storage;
}

typedef int s32;

extern "C" void fn_02b74ac8(void*);

extern "C" void fn_0344a898(void*, void*);

extern "C" void* fn_037966a8(void*);

extern "C" void fn_02d01878(void** object) {
    s32 value;
    fn_02b74ac8(*object);
    void* target = fn_037966a8(*object);
    if (target != 0) {
        value = 1;
        fn_0344a898(target, &value);
    }
}

extern "C" bool fn_02d01af0(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02d01afc(void*) { return false; }

extern "C" bool fn_02d01b04(void*) { return false; }

extern "C" bool fn_02d01b0c(void* p) { return true; }

extern "C" bool fn_02d01b18(void* p) { return false; }

extern "C" bool fn_02d01b20(void* p) { return false; }

extern "C" bool fn_02d01b28(void*) { return true; }

extern "C" void fn_02d01b30(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02d01b40(const void* object) {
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

extern "C" void* fn_02d01b48(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02d01b68(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02d01b70(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104901f0, data_10491198, data_101de994, Token,
                            data_10485ed8, data_10486e88, data_101de984, Token, data_10485ed0,
                            data_10486d38, data_101de974);

extern "C" bool fn_02d01b7c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
