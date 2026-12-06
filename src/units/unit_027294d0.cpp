#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02728ba0(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02728bf4(void* p) { return true; }

extern "C" unsigned data_104e18a4;

extern "C" float data_104e18a8;

extern "C" float data_104e18ac;

extern "C" unsigned data_104e18b0;

extern "C" const float data_1011e75c;

extern "C" const float data_1011e760;

extern "C" void fn_027294d0() {
    data_104e18a4 = 0;
    data_104e18a8 = data_1011e75c;
    data_104e18ac = data_1011e760;
    data_104e18b0 = 0x8004efu;
}

extern "C" bool fn_02729510(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_02729660(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0272966c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02729678(void* p) { return false; }

extern "C" bool fn_02729680(void* p) { return false; }

extern "C" bool fn_02729688(void* p) { return true; }

extern "C" bool fn_02729690(void* p) { return false; }

extern "C" bool fn_02729698(void* p) { return false; }

extern "C" bool fn_027296a0(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02729848(const void* object) {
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

extern "C" void* fn_02729850(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02729870(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02729878(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c918, data_1048c91c, data_1011e6c8, Token,
                            data_10485ed8, data_10486e88, data_1011e6b8, Token, data_10485ed0,
                            data_10486d38, data_1011e6a8);

extern "C" bool fn_02729884(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
