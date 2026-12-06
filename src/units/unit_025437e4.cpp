#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_026dc51c(void* object, unsigned flags);

extern "C" void fn_02543548(void* object, unsigned flags) {
    teardown::destroy<fn_026dc51c, 0, 0>(object, flags);
}

typedef int s32;

extern "C" int fn_025435e0(void*);

extern "C" void fn_025436b0(void*);

extern "C" void fn_026dc754(void*);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" bool fn_037b82e8(void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_100daca8;

extern "C" void fn_02543754(void* object) {
    struct {
        const void* f8;
        const void* fC;
    } sp;

    fn_026dc754(object);
    sp.fC = &data_10263910;
    sp.f8 = &data_100daca8;
    if ((fn_037b82e8(object, &sp.f8) == 0) && (fn_025435e0(object) != 0)) {
        fn_025436b0(object);
        fn_037b8284(object, &data_100daca8, 0);
    }
}

extern "C" bool fn_02543838(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02543844(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02543850(void* p) { return false; }

extern "C" bool fn_02543858(void* p) { return false; }

extern "C" bool fn_02543860(void* p) { return true; }

extern "C" bool fn_02543868(void* p) { return false; }

extern "C" bool fn_02543870(void* p) { return false; }

extern "C" bool fn_02543878(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02543890(const void* object) {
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

extern "C" void* fn_02543898(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025438b8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025438c0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b820, data_1048b824, data_100dac64, Pointer,
                            data_1048b214, data_1048b218, data_100dac54, Pointer, data_10485ed8,
                            data_10486e88, data_100dac44, Pointer, data_10485ed0, data_10486d38,
                            data_100dac34);

extern "C" bool fn_025438cc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
