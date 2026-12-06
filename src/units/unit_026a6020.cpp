#include "botw/ranged_handle.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void* object, unsigned flags);

struct Opaque_026a5c38 {
    unsigned char unknown_0[32];
    RangedHandle handle_20;
};

extern "C" void fn_026a5c38(Opaque_026a5c38* self, unsigned flags) {
    if (self) {
        self->handle_20.release();
        fn_037b7d90(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" bool fn_026a5cb8(void* p) { return true; }

extern "C" bool fn_026a6248(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026a6254(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026a6260(void* p) { return false; }

extern "C" bool fn_026a6268(void* p) { return false; }

extern "C" bool fn_026a6270(void* p) { return true; }

extern "C" bool fn_026a6278(void* p) { return false; }

extern "C" bool fn_026a6280(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_026a6298(const void* object) {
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

extern "C" void* fn_026a62a0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026a62c0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026a62c8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void fn_026a62d8(void* p) { *((unsigned char*)p + 40) = 0; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c544, data_1048c548, data_1010d464, Token,
                            data_10485ed8, data_10486e88, data_1010d454, Token, data_10485ed0,
                            data_10486d38, data_1010d444);

extern "C" bool fn_026a62e4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
