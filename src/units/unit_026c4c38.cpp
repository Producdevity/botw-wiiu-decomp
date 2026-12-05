#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_026c44bc(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_026c44f8(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02596418(void*, const void*);

extern "C" unsigned char data_10111518[];

extern "C" void* fn_026c4534(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(84);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02596418(storage, a);
    *(const void**)((char*)storage + 12) = data_10111518;
    *(unsigned*)((char*)storage + 76) = 0;
    *(unsigned*)((char*)storage + 80) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026c45a4(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_026c45f8(void*, void*) { return true; }

extern "C" unsigned char data_101114e8[];

extern "C" unsigned char data_101114f4[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_025964c4(void*);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_026c4af4(void* self) {
    SafeString key;
    if (true) {
        fn_025964c4(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101114e8;
        fn_030e9b44(self, (char*)self + 76, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101114f4;
    }
    fn_030e9be0(self, (char*)self + 80, &key);
}

extern "C" bool fn_026c4e60(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_026c4fd4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026c4fe0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026c4fec(void*) { return false; }

extern "C" bool fn_026c4ff4(void*) { return false; }

extern "C" bool fn_026c4ffc(void* p) { return true; }

extern "C" bool fn_026c5004(void* p) { return false; }

extern "C" bool fn_026c500c(void* p) { return false; }

extern "C" bool fn_026c5014(void*) { return true; }

extern "C" void fn_026c501c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_026c5178(const void* object) {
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

extern "C" void* fn_026c5180(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026c51a0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026c51a8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_026c51b4(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_026c51f0(void* p) { return true; }

typedef bool (*Query)(void*);

extern "C" bool fn_026c51f8(void* p) {
    void* const* vtable = *(void* const* const*)((char*)p + 12);
    return !((Query)vtable[83])(p);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c61c, data_1048c620, data_1011144c, Pointer,
                            data_1048b288, data_1048b284, data_1011142c, Pointer, data_10485ed8,
                            data_10486e88, data_1011141c, Pointer, data_10485ed0, data_10486d38,
                            data_1011140c);

extern "C" bool fn_026c5230(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
