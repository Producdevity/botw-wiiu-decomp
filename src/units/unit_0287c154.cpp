#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0287bbbc(void* context);

extern "C" void fn_0287be14(void* context);

extern "C" void fn_0287bf74(void* context) {
    __schedule_barrier();
    fn_0287bbbc(context);
    fn_0287be14(context);
}

extern "C" bool fn_0287c194(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0287c1a0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0287c1ac(void* p) { return false; }

extern "C" bool fn_0287c1b4(void* p) { return false; }

extern "C" bool fn_0287c1bc(void* p) { return true; }

extern "C" bool fn_0287c1c4(void* p) { return false; }

extern "C" bool fn_0287c1cc(void* p) { return false; }

extern "C" bool fn_0287c1d4(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0287c1ec(const void* object) {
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

extern "C" void* fn_0287c1f4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0287c214(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0287c21c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d818, data_1048d81c, data_1014c3ec, Token,
                            data_10485ed8, data_10486e88, data_1014c3dc, Token, data_10485ed0,
                            data_10486d38, data_1014c3cc);

extern "C" bool fn_0287c228(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
