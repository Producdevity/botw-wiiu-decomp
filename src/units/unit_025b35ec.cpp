#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_025b3254(void* p) { return (char*)p + 16; }

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0378da14(void* handle);

namespace {
inline void destroy(void* object, int flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378da14((char*)object + 0x10);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_025b325c(void* object, unsigned flags) { destroy(object, flags); }

extern "C" void* fn_025b32b8(void* p) { return (char*)p + 16; }

extern "C" void* fn_025b32c4(void* p) { return (char*)p + 16; }

extern "C" void* fn_025b32cc(void* p) { return (char*)p + 16; }

extern "C" void* fn_025b32d8(void* p) { return (char*)p + 16; }

typedef int s32;

extern "C" void fn_025afc10(void*, int);

extern "C" void fn_0260332c(void*, unsigned);

extern "C" void fn_025b3358(void* object, s32 flags) {
    if (object != 0) {
        fn_025afc10((char*)object + 0x50, 2);
        fn_0260332c(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

struct Opaque_025afff4;

extern "C" bool fn_025afff4(Opaque_025afff4* self, void* context);

extern "C" void fn_02603858(void*, void*);

namespace {
struct Object {
    char unknown_0[0x50];
    char field_50;
};
} // namespace

extern "C" void fn_025b342c(void* object, void* context) {
    fn_025afff4((Opaque_025afff4*)&((Object*)object)->field_50, context);
    fn_02603858(object, context);
}

extern "C" unsigned data_104d3c34;

extern "C" float data_104d3c38;

extern "C" float data_104d3c3c;

extern "C" unsigned data_104d3c40;

extern "C" const float data_100eb9b4;

extern "C" const float data_100eb9b8;

extern "C" void fn_025b35ec() {
    data_104d3c34 = 0;
    data_104d3c38 = data_100eb9b4;
    data_104d3c3c = data_100eb9b8;
    data_104d3c40 = 0x8004efu;
}

extern "C" bool fn_025b362c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025b3638(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025b3644(void* p) { return false; }

extern "C" bool fn_025b364c(void* p) { return false; }

extern "C" bool fn_025b3654(void* p) { return true; }

extern "C" bool fn_025b365c(void* p) { return false; }

extern "C" bool fn_025b3664(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_025b367c(const void* object) {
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

extern "C" void* fn_025b3684(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025b36a4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025b36ac(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048bcf8, data_1048bcfc, data_100eb998, Pointer,
                            data_1048bcf0, data_1048bcf4, data_100eb988, Pointer, data_10485ed8,
                            data_10486e88, data_100eb978, Pointer, data_10485ed0, data_10486d38,
                            data_100eb968);

extern "C" bool fn_025b36b8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
