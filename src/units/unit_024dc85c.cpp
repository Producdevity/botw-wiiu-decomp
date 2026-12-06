#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_024da398(void* object, unsigned flags);

extern "C" void fn_024db4c4(void* object, unsigned flags) {
    teardown::destroy<fn_024da398, 0, 0>(object, flags);
}

extern "C" bool fn_024dc9bc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024dc9c8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024dc9d4(void* p) { return false; }

extern "C" bool fn_024dc9dc(void* p) { return false; }

extern "C" bool fn_024dc9e4(void* p) { return true; }

extern "C" bool fn_024dc9ec(void* p) { return false; }

extern "C" bool fn_024dc9f4(void* p) { return false; }

extern "C" bool fn_024dc9fc(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_024dca14(const void* object) {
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

extern "C" void* fn_024dca1c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_024dca3c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024dca44(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b2f0, data_1048b2ec, data_100cae70, Pointer,
                            data_1048b2a0, data_1048b29c, data_100cae60, Pointer, data_10485ed8,
                            data_10486e88, data_100cae50, Pointer, data_10485ed0, data_10486d38,
                            data_100cae40);

extern "C" bool fn_024dca50(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
