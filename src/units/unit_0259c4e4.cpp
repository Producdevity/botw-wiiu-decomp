#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0259b47c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" void fn_0277e850(void* object, unsigned flags);

extern "C" void fn_0259b598(void* object, unsigned flags) {
    teardown::destroy<fn_0277e850, 0, 0>(object, flags);
}

extern "C" bool fn_0259c538(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_0259c57c(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0259c6f0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0259c6fc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0259c708(void* p) { return false; }

extern "C" bool fn_0259c710(void* p) { return false; }

extern "C" bool fn_0259c718(void* p) { return true; }

extern "C" bool fn_0259c720(void* p) { return false; }

extern "C" bool fn_0259c728(void* p) { return false; }

extern "C" bool fn_0259c730(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0259ca24(const void* object) {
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

extern "C" void* fn_0259ca2c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0259ca4c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0259ca54(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048bc48, data_1048bc4c, data_100e8c40, Pointer,
                            data_1048bc40, data_1048bc44, data_100e8c30, Pointer, data_10485ed8,
                            data_10486e88, data_100e8c20, Pointer, data_10485ed0, data_10486d38,
                            data_100e8c10);

extern "C" bool fn_0259ca64(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
