#include "botw/lookup_scalar.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_027a4270(void* p) { return true; }

extern "C" bool fn_027a4278(void* owner, const unsigned* input, const void* key) {
    return lookup_copy::store_scalar<1>(owner, input, key);
}

extern "C" bool fn_027a43d8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027a43e4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027a43f0(void* p) { return false; }

extern "C" bool fn_027a43f8(void* p) { return true; }

extern "C" bool fn_027a4400(void* p) { return false; }

extern "C" bool fn_027a4408(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_027a4568(const void* object) {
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

extern "C" void* fn_027a4570(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027a4590(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027a4598(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048ce5c, data_1048ce58, data_1012efcc, Pointer,
                            data_1048bd18, data_1048bd1c, data_1012ef5c, Pointer, data_10485ed8,
                            data_10486e88, data_1012ef4c, Pointer, data_10485ed0, data_10486d38,
                            data_1012ef3c);

extern "C" bool fn_027a461c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
