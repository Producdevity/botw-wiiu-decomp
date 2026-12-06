#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_027d920c(void* p) { return (char*)p + 64; }

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_027d92c8(void* object, unsigned flags) {
    if (object) {
        fn_0378da14(static_cast<unsigned char*>(object) + 0x24);
        fn_037b7d90(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_027d9324(void* p) { return true; }

typedef int s32;

extern "C" void fn_027d9448(void*);

extern "C" void fn_027d95c8(void*);

extern "C" void fn_037b2d64(void*, void*);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" s32 data_10134138;

extern "C" void fn_027d95f8(void** object) {
    fn_027d9448(object);
    fn_037b2d64(*object, 0);
    fn_027d95c8(object);
    fn_037b8284(object, &data_10134138, 0);
}

extern "C" bool fn_027da0f0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_027da134(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_027da2a8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027da2b4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027da2c0(void* p) { return false; }

extern "C" bool fn_027da2c8(void* p) { return false; }

extern "C" bool fn_027da2d0(void* p) { return true; }

extern "C" bool fn_027da2d8(void* p) { return false; }

extern "C" bool fn_027da2e0(void* p) { return false; }

extern "C" bool fn_027da2e8(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_027da5dc(const void* object) {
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

extern "C" void* fn_027da5e4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027da604(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027da60c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048cf24, data_1048cf20, data_10134100, Token,
                            data_10485ed8, data_10486e88, data_101340f0, Token, data_10485ed0,
                            data_10486d38, data_101340e0);

extern "C" bool fn_027da618(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
