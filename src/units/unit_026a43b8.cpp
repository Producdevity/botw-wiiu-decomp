#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02674a24(void* object, unsigned flags);

extern "C" void fn_026a41a8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02674a24, 0, 0>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_026749c0(void*, const void*);

extern "C" unsigned char data_1010cfd0[];

extern "C" void* fn_026a41fc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_026749c0(storage, arg);
    *(const void**)((char*)storage + 12) = data_1010cfd0;
    return storage;
}

extern "C" void fn_026a4260(void* object, unsigned flags) {
    teardown::destroy<fn_02674a24, 0, 0>(object, flags);
}

extern "C" bool fn_026a46ec(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026a46f8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026a4704(void*) { return false; }

extern "C" bool fn_026a470c(void*) { return false; }

extern "C" bool fn_026a4714(void* p) { return true; }

extern "C" bool fn_026a471c(void* p) { return false; }

extern "C" bool fn_026a4724(void* p) { return false; }

extern "C" bool fn_026a472c(void*) { return true; }

extern "C" void fn_026a4734(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_026a4744(const void* object) {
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

extern "C" void* fn_026a474c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026a476c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026a4774(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c53c, data_1048c540, data_1010cf7c, Pointer,
                            data_1048c33c, data_1048c340, data_1010cf6c, Pointer, data_10485ed8,
                            data_10486e88, data_1010cf5c, Pointer, data_10485ed0, data_10486d38,
                            data_1010cf4c);

extern "C" bool fn_026a4780(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
