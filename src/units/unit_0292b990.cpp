#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0292bdf8(void*, const void*);

extern "C" unsigned char data_10168594[];

extern "C" void* fn_0292b754(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(52);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0292bdf8(storage, a);
    *(const void**)((char*)storage + 12) = data_10168594;
    *(unsigned*)((char*)storage + 48) = 0;
    return storage;
}

extern "C" void fn_0292be84(void* object, unsigned flags);

extern "C" void fn_0292b7c0(void* object, unsigned flags) {
    teardown::destroy<fn_0292be84, 0, 0>(object, flags);
}

extern "C" unsigned data_104f2084;

extern "C" float data_104f2088;

extern "C" float data_104f208c;

extern "C" unsigned data_104f2090;

extern "C" const float data_1016858c;

extern "C" const float data_10168590;

extern "C" void fn_0292b990() {
    data_104f2084 = 0;
    data_104f2088 = data_1016858c;
    data_104f208c = data_10168590;
    data_104f2090 = 0x8004efu;
}

extern "C" bool fn_0292b9d0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0292ba14(void*) { return false; }

extern "C" bool fn_0292ba1c(void*) { return false; }

extern "C" bool fn_0292ba24(void* p) { return true; }

extern "C" bool fn_0292ba2c(void* p) { return false; }

extern "C" bool fn_0292ba34(void* p) { return false; }

extern "C" bool fn_0292ba3c(void*) { return true; }

extern "C" void fn_0292ba44(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0292bbe4(const void* object) {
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

extern "C" void* fn_0292bbec(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0292bc0c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0292bc14(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0292bc20(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_0292bc5c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048df54, data_1048df58, data_10168570, Pointer,
                            data_1048df4c, data_1048df50, data_10168560, Pointer, data_1048cf60,
                            data_1048cf5c, data_10168550, Token, data_10485ed8, data_10486e88,
                            data_10168540, Token, data_10485ed0, data_10486d38, data_10168530);

extern "C" bool fn_0292bc98(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
