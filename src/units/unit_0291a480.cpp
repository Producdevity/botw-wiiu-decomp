#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"
#include "botw/virtual_child_forwarding.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10164a08[];

extern "C" void* fn_02919844(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_10164a08;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_029198b0(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" int fn_02919904() { return 1; }

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" unsigned char data_101649fc[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02919b40(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101649fc;
    }
    fn_030e9d18(self, (char*)self + 32, &key);
}

extern "C" bool fn_02919b80(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02919cf4(void* p) { return false; }

extern "C" bool fn_02919cfc(void* p) { return false; }

extern "C" bool fn_02919d04(void* p) { return true; }

extern "C" bool fn_02919d0c(void* p) { return false; }

extern "C" bool fn_02919d14(void* p) { return false; }

extern "C" bool fn_02919d1c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02919e80(const void* object) {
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

extern "C" void* fn_02919e88(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02919ea8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02919eb0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048cf60, data_1048cf5c, data_101649cc, Token,
                            data_10485ed8, data_10486e88, data_101649bc, Token, data_10485ed0,
                            data_10486d38, data_101649ac);

extern "C" bool fn_02919ebc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" bool fn_02919f78(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_02919fb4(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" unsigned char data_10164bdc[];

extern "C" void* fn_02919ff0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_10164bdc;
    return storage;
}

extern "C" void fn_0291a054(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0291a0a8(void*, void*) { return true; }

extern "C" void fn_0291a478(void*) {}

extern "C" bool fn_0291a6a8(void*) { return false; }

extern "C" bool fn_0291a6b0(void*) { return false; }

extern "C" bool fn_0291a6b8(void* p) { return true; }

extern "C" bool fn_0291a6c0(void* p) { return false; }

extern "C" bool fn_0291a6c8(void* p) { return false; }

extern "C" bool fn_0291a6d0(void*) { return true; }

extern "C" void fn_0291a6d8(void*) {}

extern "C" int fn_0291a6e8(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

extern "C" void* fn_0291a6f0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0291a710(void*, const void*) { return false; }

extern "C" void fn_0291a718(void* receiver) { fn_037b7cd4(receiver, 0xffff); }
