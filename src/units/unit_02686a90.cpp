#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"

extern "C" bool fn_0268684c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02682d48(void*, const void*);

extern "C" unsigned char data_10109188[];

extern "C" void* fn_02686888(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(440);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02682d48(storage, a);
    *(const void**)((char*)storage + 12) = data_10109188;
    *(unsigned*)((char*)storage + 432) = 0;
    *(unsigned char*)((char*)storage + 436) = 1;
    return storage;
}

extern "C" void fn_02682ef0(void* object, unsigned flags);

extern "C" void fn_026868fc(void* object, unsigned flags) {
    teardown::destroy<fn_02682ef0, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_02684580(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10109168;

namespace {
struct Object {
    char padding_1B0[0x1B0];
    char member;
};
} // namespace

extern "C" void fn_026869cc(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_02684580(object);
    registration.second = &data_10263910;
    registration.first = &data_10109168;
    fn_030e9be0(object, &((Object*)object)->member, &registration.first);
}

extern "C" bool fn_02686cbc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02686cc8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02686cd4(void*) { return false; }

extern "C" bool fn_02686cdc(void*) { return false; }

extern "C" bool fn_02686ce4(void* p) { return true; }

extern "C" bool fn_02686cec(void* p) { return false; }

extern "C" bool fn_02686cf4(void* p) { return false; }

extern "C" bool fn_02686cfc(void*) { return true; }

extern "C" void fn_02686d04(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02686d14(const void* object) {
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

extern "C" void* fn_02686d1c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02686d3c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02686d44(void* receiver) { fn_037b7cd4(receiver, 0xffff); }
