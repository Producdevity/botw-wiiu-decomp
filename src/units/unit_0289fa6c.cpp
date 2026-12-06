#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_028a6850(void* object, unsigned flags);

extern "C" void fn_0289e74c(void* object, unsigned flags) {
    if (object) {
        fn_0378da14(static_cast<unsigned char*>(object) + 0xdc);
        fn_028a6850(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_0289fc94(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0289fe08(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0289fe14(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0289fe20(void* p) { return false; }

extern "C" bool fn_0289fe28(void* p) { return false; }

extern "C" bool fn_0289fe30(void* p) { return true; }

extern "C" bool fn_0289fe38(void* p) { return false; }

extern "C" bool fn_0289fe40(void* p) { return false; }

extern "C" bool fn_0289fe48(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0289ffac(const void* object) {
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

extern "C" void* fn_0289ffb4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0289ffd4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0289ffdc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048da30, data_1048da34, data_10152790, Pointer,
                            data_1048c64c, data_1048c650, data_10152780, Pointer, data_1048b5e0,
                            data_1048b5e4, data_10152760, Token, data_10485ed8, data_10486e88,
                            data_10152750, Token, data_10485ed0, data_10486d38, data_10152740);

extern "C" bool fn_028a0010(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
