#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0288fa88(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" unsigned data_104ec230;

extern "C" float data_104ec234;

extern "C" float data_104ec238;

extern "C" unsigned data_104ec23c;

extern "C" const float data_1014f440;

extern "C" const float data_1014f444;

extern "C" void fn_0288fe58() {
    data_104ec230 = 0;
    data_104ec234 = data_1014f440;
    data_104ec238 = data_1014f444;
    data_104ec23c = 0x8004efu;
}

extern "C" bool fn_0288fe98(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0288fedc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0288fee8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0288fef4(void* p) { return false; }

extern "C" bool fn_0288fefc(void* p) { return false; }

extern "C" bool fn_0288ff04(void* p) { return true; }

extern "C" bool fn_0288ff0c(void* p) { return false; }

extern "C" bool fn_0288ff14(void* p) { return false; }

extern "C" bool fn_0288ff1c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_028900c4(const void* object) {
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

extern "C" void* fn_028900cc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028900ec(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028900f4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d920, data_1048d924, data_1014f3f4, Pointer,
                            data_1048d918, data_1048d91c, data_1014f3e4, Pointer, data_10485ed8,
                            data_10486e88, data_1014f3d4, Pointer, data_10485ed0, data_10486d38,
                            data_1014f3c4);

extern "C" bool fn_02890100(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
