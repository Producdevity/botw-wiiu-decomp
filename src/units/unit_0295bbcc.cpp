#include "botw/virtual_child_forwarding.h"
#include "botw/descriptor_predicate.h"
#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0295ba58(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_0295ba94(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025e6eb4(void*, const void*);

extern "C" unsigned char data_1016da20[];

extern "C" void* fn_0295bad0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(304);
        if (!storage)
            return storage;
    }
    fn_025e6eb4(storage, arg);
    *(const void**)((char*)storage + 12) = data_1016da20;
    return storage;
}

typedef unsigned char u8;

typedef int s32;

extern "C" void fn_025e7324(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" int fn_0378a374(int, int);

struct StatefulEntry;

extern "C" StatefulEntry* fn_0378af4c(void*);

namespace {
struct Object {
    void* owner;
    char padding_4[8];
    u8* vtable;
};

struct EntryView {
    char padding_0[0x54];
    u8 state;
};
} // namespace

extern "C" void fn_0295bb34(void* self, s32 flags) {
    if (self != 0) {
        ((Object*)self)->vtable = data_1016da20;
        StatefulEntry* entry = fn_0378af4c(((Object*)self)->owner);
        if ((entry != 0) && ((s32)((EntryView*)entry)->state == 2)) {
            fn_0378a374((s32)entry, 0);
        }
        fn_025e7324(self, 0U);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" void fn_025e83d8(void* object);

extern "C" void fn_0295bbc4(void* object) { fn_025e83d8(object); }

extern "C" bool fn_0295bc20(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0295bc2c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0295bc38(void* p) { return false; }

extern "C" bool fn_0295bc40(void* p) { return false; }

extern "C" bool fn_0295bc48(void* p) { return true; }

extern "C" bool fn_0295bc50(void* p) { return false; }

extern "C" bool fn_0295bc58(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0295bc70(const void* object) {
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

extern "C" void* fn_0295bc78(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0295bc98(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0295bca0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" char data_1016da04[];

extern "C" char data_10263910[];

extern "C" bool fn_0295bcac(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_1016da04;
    return fn_037b82e8(receiver, &descriptor);
}

extern "C" char data_1016d9b4[];

extern "C" bool fn_0295bd58(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_1016d9b4;
    return fn_037b82e8(receiver, &descriptor);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b200, data_1048cf40, data_1016d9f4, Pointer,
                            data_104892c8, data_1048b1fc, data_1016d9e4, Pointer, data_10485ed8,
                            data_10486e88, data_1016d9d4, Pointer, data_10485ed0, data_10486d38,
                            data_1016d9c4);

extern "C" bool fn_0295be14(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
