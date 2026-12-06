#include "botw/runtime_type_chain.h"

extern "C" bool fn_026d56a8(void* p) { return true; }

extern "C" unsigned data_104de8fc;

extern "C" float data_104de900;

extern "C" float data_104de904;

extern "C" unsigned data_104de908;

extern "C" const float data_10114278;

extern "C" const float data_1011427c;

extern "C" void fn_026d5948() {
    data_104de8fc = 0;
    data_104de900 = data_10114278;
    data_104de904 = data_1011427c;
    data_104de908 = 0x8004efu;
}

extern "C" bool fn_026d5988(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026d5994(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026d59a0(void* p) { return false; }

extern "C" bool fn_026d59a8(void* p) { return false; }

extern "C" bool fn_026d59b0(void* p) { return true; }

extern "C" bool fn_026d59b8(void* p) { return false; }

extern "C" bool fn_026d59c0(void* p) { return false; }

extern "C" bool fn_026d59c8(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_026d59e0(const void* object) {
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

extern "C" void* fn_026d59e8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026d5a08(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026d5a10(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c6f4, data_1048c6f8, data_10114234, Token,
                            data_10485ed8, data_10486e88, data_101141fc, Token, data_10485ed0,
                            data_10486d38, data_101141ec);

extern "C" bool fn_026d5a1c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
