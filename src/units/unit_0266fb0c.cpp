#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_026a7f3c(void* object, unsigned flags);

extern "C" void fn_0266f94c(void* object, unsigned flags) {
    teardown::destroy<fn_026a7f3c, 0, 0>(object, flags);
}

extern "C" bool fn_0266fd34(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0266fd40(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0266fd4c(void* p) { return false; }

extern "C" bool fn_0266fd54(void* p) { return false; }

extern "C" bool fn_0266fd5c(void* p) { return true; }

extern "C" bool fn_0266fd64(void* p) { return false; }

extern "C" bool fn_0266fd6c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0266fd84(const void* object) {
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

extern "C" void* fn_0266fd8c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0266fdac(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0266fdb4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0266fdc0(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c304, data_1048c308, data_10105380, Pointer,
                            data_1048c1b0, data_1048c1b4, data_10105370, Pointer, data_10485ed8,
                            data_10486e88, data_10105360, Pointer, data_10485ed0, data_10486d38,
                            data_10105350);

extern "C" bool fn_0266fdc8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
