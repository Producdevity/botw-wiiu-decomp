#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_026d19cc(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_026d1a08(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_101136ec[];

extern "C" void* fn_026d1a44(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_101136ec;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026d1ab4(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_026d1b08(void*, void*) { return true; }

extern "C" void fn_026d1b6c(void*) {}

extern "C" unsigned char data_101136b8[];

extern "C" unsigned char data_101136d0[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_030ea23c(void*, void*, void*);

extern "C" void fn_026d1b70(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101136b8;
        fn_030e9d18(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101136d0;
    }
    fn_030ea23c(self, (char*)self + 36, &key);
}

extern "C" unsigned data_104de748;

extern "C" float data_104de74c;

extern "C" float data_104de750;

extern "C" unsigned data_104de754;

extern "C" const float data_101136e4;

extern "C" const float data_101136e8;

extern "C" void fn_026d1be4() {
    data_104de748 = 0;
    data_104de74c = data_101136e4;
    data_104de750 = data_101136e8;
    data_104de754 = 0x8004efu;
}

extern "C" bool fn_026d1c24(void*) { return false; }

extern "C" bool fn_026d1c2c(void*) { return false; }

extern "C" bool fn_026d1c34(void* p) { return true; }

extern "C" bool fn_026d1c3c(void* p) { return false; }

extern "C" bool fn_026d1c44(void* p) { return false; }

extern "C" bool fn_026d1c4c(void*) { return true; }

extern "C" void fn_026d1c54(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_026d1c64(const void* object) {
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

extern "C" void* fn_026d1c6c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026d1c8c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026d1c94(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c6c4, data_1048c6c8, data_10113688, Token,
                            data_10485ed8, data_10486e88, data_10113678, Token, data_10485ed0,
                            data_10486d38, data_10113668);

extern "C" bool fn_026d1ca0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
