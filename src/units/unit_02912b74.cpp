#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02912878(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10162b60[];

extern "C" void* fn_029128b4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_10162b60;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02912918(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" int fn_0291296c() { return 1; }

extern "C" void fn_02912b28(void*) {}

extern "C" unsigned data_104f0d68;

extern "C" float data_104f0d6c;

extern "C" float data_104f0d70;

extern "C" unsigned data_104f0d74;

extern "C" const float data_10162b58;

extern "C" const float data_10162b5c;

extern "C" void fn_02912b74() {
    data_104f0d68 = 0;
    data_104f0d6c = data_10162b58;
    data_104f0d70 = data_10162b5c;
    data_104f0d74 = 0x8004efu;
}

extern "C" bool fn_02912bb4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02912bc0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02912bcc(void* p) { return false; }

extern "C" bool fn_02912bd4(void* p) { return false; }

extern "C" bool fn_02912bdc(void* p) { return true; }

extern "C" bool fn_02912be4(void* p) { return false; }

extern "C" bool fn_02912bec(void* p) { return false; }

extern "C" bool fn_02912bf4(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02912c0c(const void* object) {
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

extern "C" void* fn_02912c14(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02912c34(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02912c3c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048dd74, data_1048dd78, data_10162b18, Token,
                            data_10485ed8, data_10486e88, data_10162b08, Token, data_10485ed0,
                            data_10486d38, data_10162af8);

extern "C" bool fn_02912c48(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
