#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02902210(void*, const void*);

extern "C" unsigned char data_100e6dd4[];

extern "C" void* fn_0258bcec(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(96);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02902210(storage, a);
    *(const void**)((char*)storage + 12) = data_100e6dd4;
    *(unsigned*)((char*)storage + 92) = 0;
    return storage;
}

extern "C" void fn_029022ac(void* object, unsigned flags);

extern "C" void fn_0258bd58(void* object, unsigned flags) {
    teardown::destroy<fn_029022ac, 0, 0>(object, flags);
}

extern "C" unsigned data_104d2aa4;

extern "C" float data_104d2aa8;

extern "C" float data_104d2aac;

extern "C" unsigned data_104d2ab0;

extern "C" const float data_100e6dcc;

extern "C" const float data_100e6dd0;

extern "C" void fn_0258bf28() {
    data_104d2aa4 = 0;
    data_104d2aa8 = data_100e6dcc;
    data_104d2aac = data_100e6dd0;
    data_104d2ab0 = 0x8004efu;
}

extern "C" bool fn_0258bf68(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_0258bfac(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0258bfb8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0258bfc4(void*) { return false; }

extern "C" bool fn_0258bfcc(void*) { return false; }

extern "C" bool fn_0258bfd4(void* p) { return true; }

extern "C" bool fn_0258bfdc(void* p) { return false; }

extern "C" bool fn_0258bfe4(void* p) { return false; }

extern "C" bool fn_0258bfec(void*) { return true; }

extern "C" void fn_0258bff4(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0258c194(const void* object) {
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

extern "C" void* fn_0258c19c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0258c1bc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0258c1c4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0258c1d0(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

typedef bool (*Query)(void*);

extern "C" bool fn_0258c20c(void* p) {
    void* const* vtable = *(void* const* const*)((char*)p + 12);
    return !((Query)vtable[83])(p);
}

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048bbe0, data_1048bbe4, data_100e6db0, Pointer,
                            data_1048bbd8, data_1048bbdc, data_100e6da0, Pointer, data_1048b288,
                            data_1048b284, data_100e6d90, Token, data_10485ed8, data_10486e88,
                            data_100e6d80, Token, data_10485ed0, data_10486d38, data_100e6d70);

extern "C" bool fn_0258c240(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
