#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_10168268;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_02919844(void* storage, const void* arg);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0292a5b8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(48);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02919844(storage, a);
    *(const void**)((char*)storage + 12) = &data_10168268;
    *(int*)((char*)storage + 36) = 0;
    void* field = (char*)storage + 36;
    void* member = (char*)field + 4;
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

extern "C" void fn_029198b0(void* object, unsigned flags);

extern "C" void fn_0292a658(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_029198b0, 0, 0>(object, release_flags);
}

extern "C" unsigned char data_1016824c[];

extern "C" unsigned char data_10168254[];

extern "C" void fn_02919b40(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_0292a6bc(void* self) {
    SafeString key;
    if (true) {
        fn_02919b40(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1016824c;
        fn_030e9be0(self, (char*)self + 36, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10168254;
    }
    fn_030e9aa8(self, (char*)self + 40, &key);
}

extern "C" bool fn_0292a7a8(void* p) { return false; }

extern "C" bool fn_0292a7b0(void* p) { return false; }

extern "C" bool fn_0292a7b8(void* p) { return true; }

extern "C" bool fn_0292a7c0(void* p) { return false; }

extern "C" bool fn_0292a7c8(void* p) { return false; }

extern "C" bool fn_0292a7d0(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0292a7e8(const void* object) {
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

extern "C" void* fn_0292a7f0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0292a810(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0292a818(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0292a824(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_0292a860(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048df3c, data_1048df40, data_1016823c, Pointer,
                            data_1048cf60, data_1048cf5c, data_1016822c, Pointer, data_10485ed8,
                            data_10486e88, data_1016821c, Pointer, data_10485ed0, data_10486d38,
                            data_1016820c);

extern "C" bool fn_0292a89c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
