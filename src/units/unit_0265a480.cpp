#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0265a11c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10102018[];

extern "C" void* fn_0265a1bc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_10102018;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0265a22c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0265a280(void*, void*) { return true; }

extern "C" void fn_0265a408(void*) {}

extern "C" unsigned char data_10101ff0[];

extern "C" unsigned char data_10101ffc[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_030ea1ac(void*, void*, void*);

extern "C" void fn_0265a40c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10101ff0;
        fn_030e9b44(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10101ffc;
    }
    fn_030ea1ac(self, (char*)self + 36, &key);
}

extern "C" unsigned data_104d9c34;

extern "C" float data_104d9c38;

extern "C" float data_104d9c3c;

extern "C" unsigned data_104d9c40;

extern "C" const float data_10102010;

extern "C" const float data_10102014;

extern "C" void fn_0265a480() {
    data_104d9c34 = 0;
    data_104d9c38 = data_10102010;
    data_104d9c3c = data_10102014;
    data_104d9c40 = 0x8004efu;
}

extern "C" bool fn_0265a4c0(void*) { return false; }

extern "C" bool fn_0265a4c8(void*) { return false; }

extern "C" bool fn_0265a4d0(void* p) { return true; }

extern "C" bool fn_0265a4d8(void* p) { return false; }

extern "C" bool fn_0265a4e0(void* p) { return false; }

extern "C" bool fn_0265a4e8(void*) { return true; }

extern "C" void fn_0265a4f0(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0265a500(const void* object) {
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

extern "C" void* fn_0265a508(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0265a528(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0265a530(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c250, data_1048c254, data_10101fa0, Token,
                            data_10485ed8, data_10486e88, data_10101f90, Token, data_10485ed0,
                            data_10486d38, data_10101f80);

extern "C" bool fn_0265a53c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
