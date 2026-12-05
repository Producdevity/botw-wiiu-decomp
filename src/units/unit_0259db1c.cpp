#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0259d588(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025f7b90(void*, const void*);

extern "C" unsigned char data_100e9284[];

extern "C" void* fn_0259d628(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(52);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_025f7b90(storage, a);
    *(const void**)((char*)storage + 12) = data_100e9284;
    *(unsigned*)((char*)storage + 48) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0259d694(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0259db70(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_0259dbb4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0259dbc0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0259dbcc(void*) { return false; }

extern "C" bool fn_0259dbd4(void*) { return false; }

extern "C" bool fn_0259dbdc(void* p) { return true; }

extern "C" bool fn_0259dbe4(void* p) { return false; }

extern "C" bool fn_0259dbec(void* p) { return false; }

extern "C" bool fn_0259dbf4(void*) { return true; }

extern "C" void fn_0259dbfc(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0259dd9c(const void* object) {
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

extern "C" void* fn_0259dda4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0259ddc4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0259ddcc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048bc74, data_1048bc70, data_100e9238, Pointer,
                            data_1048bc6c, data_1048bc68, data_100e9228, Pointer, data_10485ed8,
                            data_10486e88, data_100e9218, Pointer, data_10485ed0, data_10486d38,
                            data_100e9208);

extern "C" bool fn_0259ddd8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
