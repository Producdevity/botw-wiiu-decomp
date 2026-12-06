#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0378da14(void* handle);

namespace {
inline void destroy(void* object, int flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378da14((char*)object + 0x28);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_02827524(void* object, unsigned flags) { destroy(object, flags); }

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_02827574(void* object, unsigned flags) {
    if (object) {
        unsigned char* bytes = static_cast<unsigned char*>(object);
        void* second = bytes + 16;
        fn_0378da14(bytes + 28);
        fn_0378da14(second);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void* fn_028275d8(void* p) { return (char*)p + 16; }

extern "C" void* fn_028275e0(void* p) { return (char*)p + 16; }

extern "C" void* fn_028275e8(void* p) { return (char*)p + 16; }

extern "C" void* fn_028275f0(void* p) { return (char*)p + 16; }

typedef int s32;

extern "C" int fn_03487148(int, void*);

extern "C" void fn_034877bc(void*, void*, void*);

namespace {
struct Owner {
    char unknown_0[0xF4];
    s32 handle;
};
} // namespace

extern "C" void fn_028284fc(void** object, void* context) {
    struct {
        s32 first;
        s32 second;
    } args;
    s32 handle;
    s32 value;

    handle = ((Owner*)*object)->handle;
    if (handle != 0) {
        value = fn_03487148(handle, context);
        args.second = value;
        args.first = value;
        fn_034877bc((void*)handle, &args.first, 0);
    }
}

extern "C" void fn_0282818c(void*);

extern "C" void fn_0378a24c(void*, void*);

extern "C" void fn_0383e968(void*, int, int, int);

extern "C" s32 data_10463308;

extern "C" void fn_02829fb8(void** object) {
    fn_0383e968(*object, data_10463308, 2, 0);
    fn_0378a24c(*object, 0);
    fn_0282818c(object);
}

extern "C" s32 data_1046330c;

extern "C" void fn_0282a00c(void** object) {
    fn_0383e968(*object, data_1046330c, 2, 0);
    fn_0378a24c(*object, 0);
    fn_0282818c(object);
}

extern "C" bool fn_0282acdc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0282ace8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0282acf4(void* p) { return false; }

extern "C" bool fn_0282acfc(void* p) { return false; }

extern "C" bool fn_0282ad04(void* p) { return true; }

extern "C" bool fn_0282ad0c(void* p) { return false; }

extern "C" bool fn_0282ad14(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0282ad2c(const void* object) {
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

extern "C" void* fn_0282ad34(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0282ad54(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0282ad5c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_0282ad6c(void* p) { return (char*)p + 16; }

extern "C" void* fn_0282ad74(void* p) { return (char*)p + 16; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d408, data_1048d404, data_1013faf0, Pointer,
                            data_1048d0d8, data_1048d0dc, data_1013fa48, Pointer, data_10485ed8,
                            data_10486e88, data_1013fa38, Pointer, data_10485ed0, data_10486d38,
                            data_1013fa28);

extern "C" bool fn_0282ad7c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
