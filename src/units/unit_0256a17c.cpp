#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_027f0bf0(void* object, unsigned flags);

extern "C" void fn_025691c4(void* object, unsigned flags) {
    teardown::destroy<fn_027f0bf0, 0, 0>(object, flags);
}

extern "C" void fn_027f1fe0(void*, void*);

extern "C" void fn_0256921c(void* self, void* params) { fn_027f1fe0(self, params); }

typedef int s32;

extern "C" void fn_027f0e6c(void*, void*, void*, int);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" s32 data_100e1b3c;

extern "C" void fn_025693ec(void* object) {
    fn_027f0e6c(object, 0, 0, 1);
    fn_037b8284(object, &data_100e1b3c, 0);
}

extern "C" s32 data_100e1b74;

extern "C" void fn_02569aac(void* object) {
    fn_027f0e6c(object, 0, 0, 1);
    fn_037b8284(object, &data_100e1b74, 0);
}

extern "C" bool fn_0256a2dc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0256a2e8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0256a2f4(void* p) { return false; }

extern "C" bool fn_0256a2fc(void* p) { return false; }

extern "C" bool fn_0256a304(void* p) { return true; }

extern "C" bool fn_0256a30c(void* p) { return false; }

extern "C" bool fn_0256a314(void* p) { return true; }

extern "C" unsigned fn_0256a32c(void* p) { return *(unsigned*)((char*)p + 24); }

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

extern "C" void* fn_0256a334(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0256a354(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048ba74, data_1048ba70, data_100e1b18, Pointer,
                            data_1048b1a4, data_1048b1a8, data_100e1af8, Pointer, data_10485ed8,
                            data_10486e88, data_100e1ae8, Pointer, data_10485ed0, data_10486d38,
                            data_100e1ad8);

extern "C" bool fn_0256a370(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
