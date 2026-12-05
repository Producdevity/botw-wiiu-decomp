#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_101680ec;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_02919844(void* storage, const void* arg);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02929ee0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(48);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02919844(storage, a);
    *(const void**)((char*)storage + 12) = &data_101680ec;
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

extern "C" void fn_02929f80(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_029198b0, 0, 0>(object, release_flags);
}

extern "C" unsigned char data_101680c4[];

extern "C" unsigned char data_101680cc[];

extern "C" void fn_02919b40(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_02929fe4(void* self) {
    SafeString key;
    if (true) {
        fn_02919b40(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101680c4;
        fn_030e9be0(self, (char*)self + 36, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101680cc;
    }
    fn_030e9aa8(self, (char*)self + 40, &key);
}

extern "C" unsigned data_104f204c;

extern "C" float data_104f2050;

extern "C" float data_104f2054;

extern "C" unsigned data_104f2058;

extern "C" const float data_101680e4;

extern "C" const float data_101680e8;

extern "C" void fn_0292a388() {
    data_104f204c = 0;
    data_104f2050 = data_101680e4;
    data_104f2054 = data_101680e8;
    data_104f2058 = 0x8004efu;
}

extern "C" bool fn_0292a3c8(void* p) { return false; }

extern "C" bool fn_0292a3d0(void* p) { return false; }

extern "C" bool fn_0292a3d8(void* p) { return true; }

extern "C" bool fn_0292a3e0(void* p) { return false; }

extern "C" bool fn_0292a3e8(void* p) { return false; }

extern "C" bool fn_0292a3f0(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0292a408(const void* object) {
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

extern "C" void* fn_0292a410(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0292a430(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0292a438(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0292a444(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_0292a480(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048df38, data_1048df34, data_101680b4, Pointer,
                            data_1048cf60, data_1048cf5c, data_101680a4, Pointer, data_10485ed8,
                            data_10486e88, data_10168094, Pointer, data_10485ed0, data_10486d38,
                            data_10168084);

extern "C" bool fn_0292a4bc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
