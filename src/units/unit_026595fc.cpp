#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_026592a0(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_026592dc(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10101b1c[];

extern "C" void* fn_02659318(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_10101b1c;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02659384(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_026593d8(void*, void*) { return true; }

extern "C" void fn_026595b8(void*) {}

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" unsigned char data_10101afc[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_026595bc(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10101afc;
    }
    fn_030ea284(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104d9c04;

extern "C" float data_104d9c08;

extern "C" float data_104d9c0c;

extern "C" unsigned data_104d9c10;

extern "C" const float data_10101b14;

extern "C" const float data_10101b18;

extern "C" void fn_026595fc() {
    data_104d9c04 = 0;
    data_104d9c08 = data_10101b14;
    data_104d9c0c = data_10101b18;
    data_104d9c10 = 0x8004efu;
}

extern "C" bool fn_0265963c(void*) { return false; }

extern "C" bool fn_02659644(void*) { return false; }

extern "C" bool fn_0265964c(void* p) { return true; }

extern "C" bool fn_02659654(void* p) { return false; }

extern "C" bool fn_0265965c(void* p) { return false; }

extern "C" bool fn_02659664(void*) { return true; }

extern "C" void fn_0265966c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0265967c(const void* object) {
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

extern "C" void* fn_02659684(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026596a4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026596ac(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c238, data_1048c23c, data_10101aa4, Token,
                            data_10485ed8, data_10486e88, data_10101a94, Token, data_10485ed0,
                            data_10486d38, data_10101a84);

extern "C" bool fn_026596b8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
