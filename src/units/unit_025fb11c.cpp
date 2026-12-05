#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_025fae58(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_025fae94(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100f3840[];

extern "C" void* fn_025faed0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_100f3840;
    return storage;
}

extern "C" bool fn_025fb268(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025fb274(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025fb280(void*) { return false; }

extern "C" bool fn_025fb288(void*) { return false; }

extern "C" bool fn_025fb290(void* p) { return true; }

extern "C" bool fn_025fb298(void*, void*) { return true; }

extern "C" void fn_025fb2a0(void*) {}

extern "C" bool fn_025fb2a4(void* p) { return false; }

extern "C" bool fn_025fb2ac(void* p) { return false; }

extern "C" bool fn_025fb2b4(void*) { return true; }

extern "C" void fn_025fb2bc(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_025fb2cc(const void* object) {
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

extern "C" void* fn_025fb2d4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025fb2f4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025fb2fc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048be8c, data_1048be90, data_100f37fc, Token,
                            data_10485ed8, data_10486e88, data_100f37ec, Token, data_10485ed0,
                            data_10486d38, data_100f37dc);

extern "C" bool fn_025fb308(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
