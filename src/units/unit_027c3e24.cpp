#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_027c04cc(void* p) { return true; }

typedef int s32;

extern "C" void fn_02b41780(void*, void*);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" s32 data_10131580;

extern "C" void fn_027c0e38(void** object) {
    fn_02b41780(*object, 0);
    fn_037b8284(object, &data_10131580, 0);
}

extern "C" bool fn_027c18bc(void* p) { return *(unsigned*)(*(char**)((char*)p + 48) + 0) == 3u; }

extern "C" bool fn_027c404c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_027c4090(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_027c40d4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_027c4118(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_027c4324(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027c4330(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027c433c(void* p) { return false; }

extern "C" bool fn_027c4344(void* p) { return false; }

extern "C" bool fn_027c434c(void* p) { return true; }

extern "C" bool fn_027c4354(void* p) { return false; }

extern "C" bool fn_027c435c(void* p) { return false; }

extern "C" bool fn_027c4364(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_027c4978(const void* object) {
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

extern "C" void* fn_027c4980(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027c49a0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027c49a8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ceac, data_1048cea8, data_10131504, Token,
                            data_10485ed8, data_10486e88, data_101314f4, Token, data_10485ed0,
                            data_10486d38, data_101314e4);

extern "C" bool fn_027c49b4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
