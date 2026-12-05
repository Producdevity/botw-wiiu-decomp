#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100ff960[];

extern "C" void* fn_0264c6fc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_100ff960;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0264c76c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0264c7c0(void*, void*) { return true; }

extern "C" void fn_0264c9f4(void*) {}

extern "C" unsigned char data_100ff948[];

extern "C" unsigned char data_100ff93c[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_0264c9f8(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100ff948;
        fn_030e9b44(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100ff93c;
    }
    fn_030e9d18(self, (char*)self + 36, &key);
}

extern "C" bool fn_0264ca6c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_0264caa8(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" unsigned data_104d9304;

extern "C" float data_104d9308;

extern "C" float data_104d930c;

extern "C" unsigned data_104d9310;

extern "C" const float data_100ff958;

extern "C" const float data_100ff95c;

extern "C" void fn_0264cae4() {
    data_104d9304 = 0;
    data_104d9308 = data_100ff958;
    data_104d930c = data_100ff95c;
    data_104d9310 = 0x8004efu;
}

extern "C" bool fn_0264cb24(void*) { return false; }

extern "C" bool fn_0264cb2c(void*) { return false; }

extern "C" bool fn_0264cb34(void* p) { return true; }

extern "C" bool fn_0264cb3c(void* p) { return false; }

extern "C" bool fn_0264cb44(void* p) { return false; }

extern "C" bool fn_0264cb4c(void*) { return true; }

extern "C" void fn_0264cb54(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0264cb64(const void* object) {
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

extern "C" void* fn_0264cb6c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0264cb8c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0264cb94(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c1a0, data_1048c1a4, data_100ff8ec, Token,
                            data_10485ed8, data_10486e88, data_100ff8dc, Token, data_10485ed0,
                            data_10486d38, data_100ff8cc);

extern "C" bool fn_0264cba0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
