#include "botw/safe_string.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

extern "C" int fn_02935a38() { return 1; }

extern "C" unsigned char data_1016a85c[];

extern "C" unsigned char data_1016a864[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0295f99c(void*);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_02935b38(void* self) {
    SafeString key;
    if (true) {
        fn_0295f99c(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1016a85c;
        fn_030e9b44(self, (char*)self + 60, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1016a864;
    }
    fn_030e9b44(self, (char*)self + 64, &key);
}

extern "C" bool fn_02935bb4(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02935bc0(void*) { return false; }

extern "C" bool fn_02935bc8(void*) { return false; }

extern "C" bool fn_02935bd0(void* p) { return true; }

extern "C" bool fn_02935bd8(void* p) { return false; }

extern "C" bool fn_02935be0(void* p) { return false; }

extern "C" bool fn_02935be8(void*) { return true; }

extern "C" void fn_02935bf0(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02935c00(const void* object) {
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

extern "C" void* fn_02935c08(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02935c28(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02935c30(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02935c3c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" unsigned fn_02935d20(void* p) { return *(unsigned*)((char*)p + 40); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048e050, data_1048e054, data_1016a838, Pointer,
                            data_1048c4fc, data_1048c500, data_1016a828, Pointer, data_10485ed8,
                            data_10486e88, data_1016a818, Pointer, data_10485ed0, data_10486d38,
                            data_1016a808);

extern "C" bool fn_02935d2c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02935e28(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}
