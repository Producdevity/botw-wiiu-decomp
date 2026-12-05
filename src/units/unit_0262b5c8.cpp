#include "botw/virtual_child_forwarding.h"
#include "botw/ranged_handle.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0262af88(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_0262afc4(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void* object, unsigned flags);

struct Opaque_0262b134 {
    unsigned char unknown_0[40];
    RangedHandle handle_28;
};

extern "C" void fn_0262b134(Opaque_0262b134* self, unsigned flags) {
    if (self) {
        self->handle_28.release();
        fn_037b7d90(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" int fn_0262b1b4(void* object) {
    *(unsigned char*)(*(char**)((char*)object + 32)) = 0;
    return 1;
}

extern "C" unsigned char data_100fb1b8[];

extern "C" unsigned char data_100fb1cc[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ea23c(void*, void*, void*);

extern "C" void fn_030ea11c(void*, void*, void*);

extern "C" void fn_0262b4c4(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100fb1b8;
        fn_030ea23c(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100fb1cc;
    }
    fn_030ea11c(self, (char*)self + 36, &key);
}

extern "C" bool fn_0262bcf4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0262bd00(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0262bd0c(void* p) { return false; }

extern "C" bool fn_0262bd14(void* p) { return false; }

extern "C" bool fn_0262bd1c(void* p) { return true; }

extern "C" bool fn_0262bd24(void* p) { return false; }

extern "C" bool fn_0262bd2c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0262bd44(const void* object) {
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

extern "C" void* fn_0262bd4c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0262bd6c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0262bd74(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_0262bd80(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c094, data_1048c098, data_100faee8, Token,
                            data_10485ed8, data_10486e88, data_100faed8, Token, data_10485ed0,
                            data_10486d38, data_100faec8);

extern "C" bool fn_0262bdc4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
