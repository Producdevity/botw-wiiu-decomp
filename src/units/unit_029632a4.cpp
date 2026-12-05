#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0295f56c(void*, const void*);

extern "C" unsigned char data_1016ebf8[];

extern "C" void* fn_02963064(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(64);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0295f56c(storage, a);
    *(const void**)((char*)storage + 12) = data_1016ebf8;
    *(unsigned*)((char*)storage + 60) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_029630d0(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02963124(void*, void*) { return true; }

extern "C" void fn_02963134(void*) {}

extern "C" unsigned data_104f3374;

extern "C" float data_104f3378;

extern "C" float data_104f337c;

extern "C" unsigned data_104f3380;

extern "C" const float data_1016ebf0;

extern "C" const float data_1016ebf4;

extern "C" void fn_029632a4() {
    data_104f3374 = 0;
    data_104f3378 = data_1016ebf0;
    data_104f337c = data_1016ebf4;
    data_104f3380 = 0x8004efu;
}

extern "C" bool fn_029632e4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_02963328(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02963334(void*) { return false; }

extern "C" bool fn_0296333c(void*) { return false; }

extern "C" bool fn_02963344(void* p) { return true; }

extern "C" bool fn_0296334c(void* p) { return false; }

extern "C" bool fn_02963354(void* p) { return false; }

extern "C" bool fn_0296335c(void*) { return true; }

extern "C" void fn_02963364(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02963504(const void* object) {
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

extern "C" void* fn_0296350c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0296352c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02963534(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02963540(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" unsigned fn_02963624(void* p) { return *(unsigned*)((char*)p + 40); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048e178, data_1048e17c, data_1016ebc8, Pointer,
                            data_1048c4fc, data_1048c500, data_1016ebb8, Pointer, data_10485ed8,
                            data_10486e88, data_1016eba8, Pointer, data_10485ed0, data_10486d38,
                            data_1016eb98);

extern "C" bool fn_0296362c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
