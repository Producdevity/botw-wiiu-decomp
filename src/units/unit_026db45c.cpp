#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

struct Opaque_02a2d920;

extern "C" bool fn_02a2d920(const Opaque_02a2d920* object, unsigned int value);

extern "C" char* data_10463798;

extern "C" unsigned char fn_026da6b4(void) {
    int result = 0;
    if (data_10463798 != 0 && fn_02a2d920((const Opaque_02a2d920*)data_10463798, 3) != 0) {
        result = 1;
    }
    return result;
}

extern "C" unsigned char fn_026da704(void) {
    int result = 0;
    if (data_10463798 != 0 && fn_02a2d920((const Opaque_02a2d920*)data_10463798, 4) != 0) {
        result = 1;
    }
    return result;
}

extern "C" unsigned char fn_026da754(void) {
    int result = 0;
    if (data_10463798 != 0 && fn_02a2d920((const Opaque_02a2d920*)data_10463798, 2) != 0) {
        result = 1;
    }
    return result;
}

extern "C" unsigned char fn_026da7a4(void) {
    int result = 0;
    if (data_10463798 != 0 && fn_02a2d920((const Opaque_02a2d920*)data_10463798, 7) != 0) {
        result = 1;
    }
    return result;
}

extern "C" unsigned char fn_026da7f4(void) {
    int result = 0;
    if (data_10463798 != 0 && fn_02a2d920((const Opaque_02a2d920*)data_10463798, 6) != 0) {
        result = 1;
    }
    return result;
}

extern "C" bool fn_026db688(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_026db7fc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026db808(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026db814(void* p) { return false; }

extern "C" bool fn_026db81c(void* p) { return false; }

extern "C" bool fn_026db824(void* p) { return true; }

extern "C" bool fn_026db82c(void* p) { return true; }

extern "C" bool fn_026db838(void* p) { return false; }

extern "C" bool fn_026db840(void* p) { return false; }

extern "C" bool fn_026db848(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_026db9ac(const void* object) {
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

extern "C" void* fn_026db9b4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026db9d4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026db9dc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c740, data_1048c744, data_1011519c, Token,
                            data_10485ed8, data_10486e88, data_1011518c, Token, data_10485ed0,
                            data_10486d38, data_1011517c);

extern "C" bool fn_026db9e8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
