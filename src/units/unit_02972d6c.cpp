#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_029728c4(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_02972900(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_0297293c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02972978(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_101718c8[];

extern "C" void* fn_029729cc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_101718c8;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_02972a38(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" void fn_02972d28(void*) {}

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" unsigned char data_101718a8[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02972d2c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101718a8;
    }
    fn_030e9b44(self, (char*)self + 32, &key);
}

extern "C" bool fn_02972f94(void*) { return false; }

extern "C" bool fn_02972f9c(void*) { return false; }

extern "C" bool fn_02972fa4(void* p) { return true; }

extern "C" bool fn_02972fac(void*, void*) { return true; }

extern "C" bool fn_02972fb4(void* p) { return false; }

extern "C" bool fn_02972fbc(void* p) { return false; }

extern "C" bool fn_02972fc4(void*) { return true; }

extern "C" void fn_02972fcc(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02972fdc(const void* object) {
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

extern "C" void* fn_02972fe4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02973004(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0297300c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e26c, data_1048e270, data_10171878, Token,
                            data_10485ed8, data_10486e88, data_10171868, Token, data_10485ed0,
                            data_10486d38, data_10171858);

extern "C" bool fn_02973018(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
