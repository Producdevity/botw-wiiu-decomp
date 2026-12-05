#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0261ff14(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_0261ff50(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02652f6c(void*, const void*);

extern "C" unsigned char data_100f8e38[];

extern "C" void* fn_0261ff8c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(188);
        if (!storage)
            return storage;
    }
    fn_02652f6c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100f8e38;
    return storage;
}

extern "C" void fn_02652fd0(void* object, unsigned flags);

extern "C" void fn_0261fff0(void* object, unsigned flags) {
    teardown::destroy<fn_02652fd0, 0, 0>(object, flags);
}

typedef int s32;

extern "C" int fn_02653024(void*);

extern "C" void fn_0295ab5c(void*);

extern "C" s32 fn_02620044(void** object) {
    if (fn_02653024(object) == 0) {
        return 0;
    }
    fn_0295ab5c(*object);
    return 1;
}

extern "C" bool fn_02620440(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0262044c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02620458(void*) { return false; }

extern "C" bool fn_02620460(void*) { return false; }

extern "C" bool fn_02620468(void* p) { return true; }

extern "C" bool fn_02620470(void* p) { return false; }

extern "C" bool fn_02620478(void* p) { return false; }

extern "C" bool fn_02620480(void*) { return true; }

extern "C" void fn_02620488(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02620498(const void* object) {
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

extern "C" void* fn_026204a0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026204c0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026204c8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048c014, data_1048c018, data_100f8e14, Pointer,
                            data_1048c00c, data_1048c010, data_100f8e04, Pointer, data_1048b5e0,
                            data_1048b5e4, data_100f8de4, Token, data_10485ed8, data_10486e88,
                            data_100f8dd4, Token, data_10485ed0, data_10486d38, data_100f8dc4);

extern "C" bool fn_02620538(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
