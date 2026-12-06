#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_028ea768(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_028ea7bc(void* p) { return true; }

extern "C" unsigned char data_1015c588[];

extern "C" unsigned char data_1015c578[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_025964c4(void*);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_028eaa14(void* self) {
    SafeString key;
    if (true) {
        fn_025964c4(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1015c588;
        fn_030e9aa8(self, (char*)self + 76, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1015c578;
    }
    fn_030e9aa8(self, (char*)self + 84, &key);
}

extern "C" void fn_0259766c(void* object);

extern "C" int fn_02b67054(void* owner, int value);

namespace {
struct Object {
    void* owner;
    char unknown_4[0x58];
    int count;
};
} // namespace

extern "C" void fn_028eaa90(void* object) {
    Object* self = (Object*)object;
    if (fn_02b67054(self->owner, 1) == 0) {
        self->count += 1;
    }
    fn_0259766c(object);
}

extern "C" bool fn_028ead98(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_028eae00(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028eae0c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028eae18(void* p) { return false; }

extern "C" bool fn_028eae20(void* p) { return false; }

extern "C" bool fn_028eae28(void* p) { return true; }

extern "C" bool fn_028eae30(void* p) { return false; }

extern "C" bool fn_028eae38(void* p) { return false; }

extern "C" bool fn_028eae40(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_028eafa4(const void* object) {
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
    unsigned char unknown_0[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_028eafac(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028eafcc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028eafd4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_028eafe0(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

typedef bool (*Query)(void*);

extern "C" bool fn_028eb01c(void* p) {
    void* const* vtable = *(void* const* const*)((char*)p + 12);
    return !((Query)vtable[83])(p);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048dbec, data_1048dbe8, data_1015c54c, Pointer,
                            data_1048b288, data_1048b284, data_1015c53c, Pointer, data_10485ed8,
                            data_10486e88, data_1015c52c, Pointer, data_10485ed0, data_10486d38,
                            data_1015c51c);

extern "C" bool fn_028eb050(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
