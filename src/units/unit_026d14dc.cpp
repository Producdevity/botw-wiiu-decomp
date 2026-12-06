#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026d0d84(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_026d0dd8(void* p) { return true; }

extern "C" unsigned data_104de724;

extern "C" float data_104de728;

extern "C" float data_104de72c;

extern "C" unsigned data_104de730;

extern "C" const float data_101133e8;

extern "C" const float data_101133ec;

extern "C" void fn_026d14dc() {
    data_104de724 = 0;
    data_104de728 = data_101133e8;
    data_104de72c = data_101133ec;
    data_104de730 = 0x8004efu;
}

extern "C" bool fn_026d151c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026d1528(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026d1534(void* p) { return false; }

extern "C" bool fn_026d153c(void* p) { return false; }

extern "C" bool fn_026d1544(void* p) { return true; }

extern "C" bool fn_026d154c(void* p) { return false; }

extern "C" bool fn_026d1554(void* p) { return false; }

extern "C" bool fn_026d155c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_026d1574(const void* object) {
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

extern "C" void* fn_026d157c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026d159c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026d15a4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c6b4, data_1048c6b8, data_10113320, Token,
                            data_10485ed8, data_10486e88, data_10113310, Token, data_10485ed0,
                            data_10486d38, data_10113300);

extern "C" bool fn_026d15b0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
