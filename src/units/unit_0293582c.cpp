#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_029350a4(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_029350f8(void* p) { return true; }

extern "C" unsigned data_104f26c8;

extern "C" float data_104f26cc;

extern "C" float data_104f26d0;

extern "C" unsigned data_104f26d4;

extern "C" const float data_1016a6b8;

extern "C" const float data_1016a6bc;

extern "C" void fn_0293582c() {
    data_104f26c8 = 0;
    data_104f26cc = data_1016a6b8;
    data_104f26d0 = data_1016a6bc;
    data_104f26d4 = 0x8004efu;
}

extern "C" bool fn_0293586c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02935878(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02935884(void* p) { return false; }

extern "C" bool fn_0293588c(void* p) { return false; }

extern "C" bool fn_02935894(void* p) { return true; }

extern "C" bool fn_0293589c(void* p) { return false; }

extern "C" bool fn_029358a4(void* p) { return false; }

extern "C" bool fn_029358ac(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_029358c4(const void* object) {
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

extern "C" void* fn_029358cc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_029358ec(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_029358f4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e040, data_1048e044, data_1016a5e0, Token,
                            data_10485ed8, data_10486e88, data_1016a5d0, Token, data_10485ed0,
                            data_10486d38, data_1016a5c0);

extern "C" bool fn_02935900(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
