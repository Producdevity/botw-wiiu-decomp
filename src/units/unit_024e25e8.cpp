#include "botw/teardown.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_024e1d08(void* p) { return true; }

extern "C" bool fn_024e1d10(void* p) { return false; }

extern "C" void fn_024df7dc(void* object, unsigned flags);

extern "C" void fn_024e1db8(void* object, unsigned flags) {
    teardown::destroy<fn_024df7dc, 0, 0>(object, flags);
}

typedef int s32;

struct AppearFromTarget;

extern "C" void fn_024e1284(AppearFromTarget*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_100cbd7c;

extern "C" void fn_024e2514(void* object) {
    struct {
        const void* string;
        const void* vtable;
    } name;

    fn_024e1284((AppearFromTarget*)object);
    name.vtable = &data_10263910;
    name.string = &data_100cbd7c;
    fn_030e9be0(object, (char*)object + 0x50, &name.string);
}

extern "C" bool fn_024e263c(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_024e27b0(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_024e27bc(void* p) { return false; }

extern "C" bool fn_024e27c4(void* p) { return false; }

extern "C" bool fn_024e27cc(void* p) { return true; }

extern "C" bool fn_024e27d4(void* p) { return false; }

extern "C" bool fn_024e27dc(void* p) { return false; }

extern "C" bool fn_024e27e4(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_024e2948(const void* object) {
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

extern "C" void* fn_024e2950(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_024e2970(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024e2978(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_024e2984(void* p) { return true; }

extern "C" bool fn_024e298c(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b37c, data_1048b378, data_100cbd08, Pointer,
                            data_1048b36c, data_1048b368, data_100cbcf8, Pointer, data_10485ed8,
                            data_10486e88, data_100cbce8, Pointer, data_10485ed0, data_10486d38,
                            data_100cbcd8);

extern "C" bool fn_024e2994(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
