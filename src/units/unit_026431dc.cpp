#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0264249c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

typedef void* (*Getter)(void*);

extern "C" bool fn_026424f0(void* self) {
    void* const* vtable = *(void* const* const*)((char*)self + 12);
    void* first = ((Getter)vtable[212 / 4])(self);
    if (first) {
        vtable = *(void* const* const*)((char*)first + 12);
        if (((Getter)vtable[44 / 4])(first))
            return true;
    }
    return false;
}

extern "C" bool fn_02642554(void* self) {
    void* const* vtable = *(void* const* const*)((char*)self + 12);
    void* first = ((Getter)vtable[53])(self);
    if (first) {
        vtable = *(void* const* const*)((char*)first + 12);
        if (((Getter)vtable[9])(first))
            return true;
    }
    return false;
}

extern "C" bool fn_026425b8(void* p) { return true; }

extern "C" bool fn_02643404(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02643448(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_0264348c(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02643600(void* p) { return false; }

extern "C" bool fn_02643608(void* p) { return false; }

extern "C" bool fn_02643610(void* p) { return true; }

extern "C" bool fn_02643618(void* p) { return false; }

extern "C" bool fn_02643620(void* p) { return false; }

extern "C" bool fn_02643628(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02643aac(const void* object) {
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

extern "C" void* fn_02643ab4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02643ad4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02643adc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c150, data_1048c154, data_100fe29c, Token,
                            data_10485ed8, data_10486e88, data_100fe28c, Token, data_10485ed0,
                            data_10486d38, data_100fe27c);

extern "C" bool fn_02643ae8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
