#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026e2a40(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_026e2a94(void* p) { return true; }

extern "C" bool fn_026e35c4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_026e3714(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026e3720(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026e372c(void* p) { return false; }

extern "C" bool fn_026e3734(void* p) { return false; }

extern "C" bool fn_026e373c(void* p) { return true; }

extern "C" bool fn_026e3744(void* p) { return false; }

extern "C" bool fn_026e374c(void* p) { return false; }

extern "C" bool fn_026e3754(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_026e38fc(const void* object) {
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

extern "C" void* fn_026e3904(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026e3924(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026e392c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c788, data_1048c784, data_101166b8, Token,
                            data_10485ed8, data_10486e88, data_101166a8, Token, data_10485ed0,
                            data_10486d38, data_10116698);

extern "C" bool fn_026e3938(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
