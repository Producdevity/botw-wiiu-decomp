#include "botw/runtime_type_chain.h"

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_02862dd4(void* object, unsigned flags);

extern "C" void fn_02870980(void* object, unsigned flags) {
    if (object) {
        fn_0378da14(static_cast<unsigned char*>(object) + 0x2c);
        fn_02862dd4(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

typedef int s32;

extern "C" void fn_0286322c(void*);

namespace {
struct Object {
    char unknown_0[0xC];
    void* const* vtable;
};
} // namespace

extern "C" void fn_02870aa8(void* object) {
    fn_0286322c(object);
    ((s32 (*)(void*, s32))((Object*)object)->vtable[71])(object, 0);
}

extern "C" void fn_028632f8(void*);

extern "C" int fn_02e1afcc(void*);

extern "C" int fn_037b7cac(void*);

extern "C" void fn_02870af4(void* object) {
    if ((fn_02e1afcc(0) == 0) && (fn_037b7cac(object) == 0)) {
        fn_028632f8(object);
    }
}

extern "C" bool fn_02870ca0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02870cac(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02870cb8(void* p) { return false; }

extern "C" bool fn_02870cc0(void* p) { return false; }

extern "C" bool fn_02870cc8(void* p) { return true; }

extern "C" bool fn_02870cd0(void* p) { return false; }

extern "C" bool fn_02870cd8(void* p) { return false; }

extern "C" bool fn_02870ce0(void* p) { return true; }

extern "C" unsigned fn_02870cf8(void* p) { return *(unsigned*)((char*)p + 24); }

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

extern "C" void* fn_02870d00(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02870d20(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d7a8, data_1048d7ac, data_1014a46c, Pointer,
                            data_1048d718, data_1048d71c, data_1014a45c, Pointer, data_10485ed8,
                            data_10486e88, data_1014a44c, Pointer, data_10485ed0, data_10486d38,
                            data_1014a43c);

extern "C" bool fn_02870d34(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_025e754c(void*, void*);

extern "C" void fn_028711a4(void* self, void* params) { fn_025e754c(self, params); }
