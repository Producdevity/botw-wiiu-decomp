#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_026d8360(void* object, unsigned flags);

extern "C" void fn_02629028(void* object, unsigned flags) {
    teardown::destroy<fn_026d8360, 0, 0>(object, flags);
}

extern "C" void fn_026d8580(void*);

extern "C" void fn_02629314(char* self) {
    fn_026d8580(self);
    **(char**)(self + 0x34) = 0;
}

extern "C" unsigned char data_100fa984[];

extern "C" unsigned char data_100fa994[];

extern "C" const unsigned char data_10263910;

struct InWaterSelect;

extern "C" void fn_026d8584(InWaterSelect*);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_030ea23c(void*, void*, void*);

extern "C" void fn_0262934c(void* self) {
    SafeString key;
    if (true) {
        fn_026d8584((InWaterSelect*)self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100fa984;
        fn_030e9b44(self, (char*)self + 48, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100fa994;
    }
    fn_030ea23c(self, (char*)self + 52, &key);
}

extern "C" bool fn_026295f0(void* p) { return false; }

extern "C" bool fn_026295f8(void* p) { return false; }

extern "C" bool fn_02629600(void* p) { return true; }

extern "C" bool fn_02629608(void* p) { return false; }

extern "C" bool fn_02629610(void* p) { return false; }

extern "C" bool fn_02629618(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02629630(const void* object) {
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

extern "C" void* fn_02629638(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02629658(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02629660(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0262966c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c07c, data_1048c080, data_100fa8f8, Pointer,
                            data_1048c074, data_1048c078, data_100fa8e8, Pointer, data_10485ed8,
                            data_10486e88, data_100fa8d8, Pointer, data_10485ed0, data_10486d38,
                            data_100fa8c8);

extern "C" bool fn_026296a8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
