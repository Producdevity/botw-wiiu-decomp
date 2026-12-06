#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0294929c(void* object);

extern "C" void fn_0277f22c(void* object, int flags);

extern "C" void fn_02949504(void* object, int flags) {
    fn_0294929c(object);
    fn_0277f22c(object, flags);
}

extern "C" bool fn_0294a38c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0294a3d0(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0294a544(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0294a550(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0294a55c(void* p) { return false; }

extern "C" bool fn_0294a564(void* p) { return false; }

extern "C" bool fn_0294a56c(void* p) { return true; }

extern "C" bool fn_0294a574(void* p) { return false; }

extern "C" bool fn_0294a57c(void* p) { return false; }

extern "C" bool fn_0294a584(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0294a878(const void* object) {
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

extern "C" void* fn_0294a880(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0294a8a0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0294a8a8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048e108, data_1048e10c, data_1016cad8, Pointer,
                            data_1048bc40, data_1048bc44, data_1016cab8, Pointer, data_10485ed8,
                            data_10486e88, data_1016caa8, Pointer, data_10485ed0, data_10486d38,
                            data_1016ca98);

extern "C" bool fn_0294a8b8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
