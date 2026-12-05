#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02659c14(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_02659c50(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10101e6c[];

extern "C" void* fn_02659c8c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_10101e6c;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02659cfc(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02659d50(void*, void*) { return true; }

extern "C" void fn_02659f2c(void*) {}

extern "C" unsigned char data_10101e44[];

extern "C" unsigned char data_10101e50[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_030ea1ac(void*, void*, void*);

extern "C" void fn_02659f30(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10101e44;
        fn_030e9b44(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10101e50;
    }
    fn_030ea1ac(self, (char*)self + 36, &key);
}

extern "C" unsigned data_104d9c24;

extern "C" float data_104d9c28;

extern "C" float data_104d9c2c;

extern "C" unsigned data_104d9c30;

extern "C" const float data_10101e64;

extern "C" const float data_10101e68;

extern "C" void fn_02659fa4() {
    data_104d9c24 = 0;
    data_104d9c28 = data_10101e64;
    data_104d9c2c = data_10101e68;
    data_104d9c30 = 0x8004efu;
}

extern "C" bool fn_02659fe4(void*) { return false; }

extern "C" bool fn_02659fec(void*) { return false; }

extern "C" bool fn_02659ff4(void* p) { return true; }

extern "C" bool fn_02659ffc(void* p) { return false; }

extern "C" bool fn_0265a004(void* p) { return false; }

extern "C" bool fn_0265a00c(void*) { return true; }

extern "C" void fn_0265a014(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0265a024(const void* object) {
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

extern "C" void* fn_0265a02c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0265a04c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0265a054(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c248, data_1048c24c, data_10101dd8, Token,
                            data_10485ed8, data_10486e88, data_10101dc8, Token, data_10485ed0,
                            data_10486d38, data_10101db8);

extern "C" bool fn_0265a060(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
