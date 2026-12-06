#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" float fn_02855e60(void* p) { return *(float*)(*(char**)((char*)p + 116) + 0); }

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02855f7c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02855fd0(void* p) { return true; }

extern "C" bool fn_02856fa8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_028570f8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02857104(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02857110(void* p) { return false; }

extern "C" bool fn_02857118(void* p) { return false; }

extern "C" bool fn_02857120(void* p) { return true; }

extern "C" bool fn_02857128(void* p) { return false; }

extern "C" bool fn_02857130(void* p) { return false; }

extern "C" bool fn_02857138(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_028572e0(const void* object) {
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

extern "C" void* fn_028572e8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02857308(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02857310(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d6e4, data_1048d6e0, data_10146ec4, Token,
                            data_10485ed8, data_10486e88, data_10146eb4, Token, data_10485ed0,
                            data_10486d38, data_10146ea4);

extern "C" bool fn_0285731c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
