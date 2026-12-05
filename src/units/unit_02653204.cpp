#include "botw/teardown.h"
#include "botw/descriptor_predicate.h"
#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025918dc(void*, const void*);

extern "C" unsigned char data_10100bd0[];

extern "C" void* fn_02652f6c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(188);
        if (!storage)
            return storage;
    }
    fn_025918dc(storage, arg);
    *(const void**)((char*)storage + 12) = data_10100bd0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02652fd0(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02653258(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02653264(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02653270(void* p) { return false; }

extern "C" bool fn_02653278(void* p) { return false; }

extern "C" bool fn_02653280(void* p) { return true; }

extern "C" bool fn_02653288(void* p) { return false; }

extern "C" bool fn_02653290(void* p) { return false; }

extern "C" bool fn_02653298(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_026532b0(const void* object) {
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

extern "C" void* fn_026532b8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026532d8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026532e0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" char data_10100b80[];

extern "C" char data_10263910[];

extern "C" bool fn_026532ec(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_10100b80;
    return fn_037b82e8(receiver, &descriptor);
}

extern "C" bool fn_02653328(void* p) { return true; }

extern "C" bool fn_02653330(void* p) { return false; }

extern "C" bool fn_02653338(void* p) { return false; }

extern "C" bool fn_02653340(void* p) { return false; }

extern "C" bool fn_02653348(void* p) { return false; }

extern "C" bool fn_02653350(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c00c, data_1048c010, data_10100bb8, Pointer,
                            data_1048b5e0, data_1048b5e4, data_10100ba8, Pointer, data_10485ed8,
                            data_10486e88, data_10100b98, Pointer, data_10485ed0, data_10486d38,
                            data_10100b88);

extern "C" bool fn_02653358(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
