#include "botw/runtime_type_chain.h"

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_026f7208(void* object, unsigned flags);

extern "C" void fn_025f0418(void* object, unsigned flags) {
    if (object) {
        fn_0378da14(static_cast<unsigned char*>(object) + 0x144);
        fn_0378da14(static_cast<unsigned char*>(object) + 0x138);
        fn_026f7208(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_025f1bc0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025f1bcc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025f1bd8(void* p) { return false; }

extern "C" bool fn_025f1be0(void* p) { return false; }

extern "C" bool fn_025f1be8(void* p) { return true; }

extern "C" bool fn_025f1bf0(void* p) { return false; }

extern "C" bool fn_025f1bf8(void* p) { return false; }

extern "C" bool fn_025f1c00(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_025f1d64(const void* object) {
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

extern "C" void* fn_025f1d6c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025f1d8c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025f1d94(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048be38, data_1048be34, data_100f1e6c, Pointer,
                            data_1048b788, data_1048b78c, data_100f1e5c, Pointer, data_1048b5e0,
                            data_1048b5e4, data_100f1e3c, Token, data_10485ed8, data_10486e88,
                            data_100f1e2c, Token, data_10485ed0, data_10486d38, data_100f1e1c);

extern "C" bool fn_025f1df0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
