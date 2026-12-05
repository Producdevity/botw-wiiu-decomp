#include "botw/teardown.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02d01c38(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_02d01c8c(void* p) { return false; }

extern "C" bool fn_02d01c94(void*, void*) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_101debf0[];

extern "C" void* fn_02d01c9c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_101debf0;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" bool fn_02d01e38(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" unsigned char data_101debd8[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02d02c24(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101debd8;
    }
    fn_030e9be0(self, (char*)self + 32, &key);
}

extern "C" bool fn_02d02f98(void*) { return false; }

extern "C" bool fn_02d02fa0(void*) { return false; }

extern "C" bool fn_02d02fa8(void* p) { return true; }

extern "C" bool fn_02d02fb0(void* p) { return false; }

extern "C" bool fn_02d02fb8(void* p) { return false; }

extern "C" bool fn_02d02fc0(void*) { return true; }

extern "C" void fn_02d02fc8(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02d02fd8(const void* object) {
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

extern "C" void* fn_02d02fe0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02d03000(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02d03008(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104901f4, data_1049119c, data_101deb18, Token,
                            data_10485ed8, data_10486e88, data_101deb08, Token, data_10485ed0,
                            data_10486d38, data_101deaf8);

extern "C" bool fn_02d03014(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
