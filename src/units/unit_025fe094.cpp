#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_025fdb88(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_025fdbc4(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" bool fn_025fdc00(void* p) { return false; }

extern "C" int data_100f41b0;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_037b7cf0(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_025fdc08(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = &data_100f41b0;
    void* member = (char*)storage + 32;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025fdc9c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_025fdcf0(void* p) { return true; }

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" unsigned char data_100f4190[];

extern "C" void fn_025fe054(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100f4190;
    }
    fn_030e9aa8(self, (char*)self + 32, &key);
}

extern "C" bool fn_025fe2bc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025fe2c8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025fe2d4(void* p) { return false; }

extern "C" bool fn_025fe2dc(void* p) { return false; }

extern "C" bool fn_025fe2e4(void* p) { return true; }

extern "C" bool fn_025fe2ec(void* p) { return false; }

extern "C" bool fn_025fe2f4(void* p) { return false; }

extern "C" bool fn_025fe2fc(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_025fe314(const void* object) {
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

extern "C" void* fn_025fe31c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025fe33c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025fe344(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bebc, data_1048bec0, data_100f4138, Token,
                            data_10485ed8, data_10486e88, data_100f4128, Token, data_10485ed0,
                            data_10486d38, data_100f4118);

extern "C" bool fn_025fe350(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
