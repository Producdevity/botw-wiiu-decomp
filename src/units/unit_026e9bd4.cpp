#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

struct ProcAccessor;

extern "C" void fn_031f9d70(ProcAccessor*, unsigned);

extern "C" void fn_037b7d90(void*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_031f9d70((ProcAccessor*)((char*)object + 0x34), 2U);
        fn_037b7d90(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_026e91a0(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_026e9200(void* p) { return true; }

extern "C" void fn_026e9208(void* object) {
    *(unsigned char*)((char*)object + 64) = 0;
    *(unsigned char*)((char*)object + 65) = 0;
}

extern "C" bool fn_026e9c28(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026e9c34(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026e9c40(void* p) { return false; }

extern "C" bool fn_026e9c48(void* p) { return false; }

extern "C" bool fn_026e9c50(void* p) { return true; }

extern "C" bool fn_026e9c58(void* p) { return false; }

extern "C" bool fn_026e9c60(void* p) { return false; }

extern "C" bool fn_026e9c68(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_026e9c80(const void* object) {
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

extern "C" void* fn_026e9c88(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026e9ca8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026e9cb0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c7e0, data_1048c7dc, data_10117bac, Token,
                            data_10485ed8, data_10486e88, data_10117b9c, Token, data_10485ed0,
                            data_10486d38, data_10117b8c);

extern "C" bool fn_026e9cbc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
