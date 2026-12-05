#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02919844(void*, const void*);

extern "C" unsigned char data_10165c60[];

extern "C" void* fn_0292004c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02919844(storage, a);
    *(const void**)((char*)storage + 12) = data_10165c60;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_029198b0(void* object, unsigned flags);

extern "C" void fn_029200b8(void* object, unsigned flags) {
    teardown::destroy<fn_029198b0, 0, 0>(object, flags);
}

extern "C" unsigned data_104f170c;

extern "C" float data_104f1710;

extern "C" float data_104f1714;

extern "C" unsigned data_104f1718;

extern "C" const float data_10165c58;

extern "C" const float data_10165c5c;

extern "C" void fn_02920414() {
    data_104f170c = 0;
    data_104f1710 = data_10165c58;
    data_104f1714 = data_10165c5c;
    data_104f1718 = 0x8004efu;
}

extern "C" bool fn_02920454(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_02920498(void*) { return false; }

extern "C" bool fn_029204a0(void*) { return false; }

extern "C" bool fn_029204a8(void* p) { return true; }

extern "C" bool fn_029204b0(void* p) { return false; }

extern "C" bool fn_029204b8(void* p) { return false; }

extern "C" bool fn_029204c0(void*) { return true; }

extern "C" void fn_029204c8(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02920668(const void* object) {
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

extern "C" void* fn_02920670(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02920690(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02920698(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_029206a4(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_029206e0(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048de7c, data_1048de80, data_10165c2c, Pointer,
                            data_1048cf60, data_1048cf5c, data_10165c1c, Pointer, data_10485ed8,
                            data_10486e88, data_10165c0c, Pointer, data_10485ed0, data_10486d38,
                            data_10165bfc);

extern "C" bool fn_0292071c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
