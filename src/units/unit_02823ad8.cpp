#include "botw/runtime_type_chain.h"

extern "C" bool fn_02823d20(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02823d2c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02823d38(void* p) { return false; }

extern "C" bool fn_02823d40(void* p) { return false; }

extern "C" bool fn_02823d48(void* p) { return true; }

extern "C" bool fn_02823d50(void* p) { return false; }

extern "C" bool fn_02823d58(void* p) { return false; }

extern "C" bool fn_02823d60(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02823d78(const void* object) {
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

extern "C" void* fn_02823d80(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02823da0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02823da8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_02823f00(void* p) { return (char*)p + 16; }

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_02823f08(void* object, unsigned flags) {
    if (object) {
        unsigned char* bytes = static_cast<unsigned char*>(object);
        void* second = bytes + 16;
        fn_0378da14(bytes + 28);
        fn_0378da14(second);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void* fn_02823f6c(void* p) { return (char*)p + 16; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d388, data_1048d38c, data_1013f150, Pointer,
                            data_1048d0d8, data_1048d0dc, data_1013f0d8, Pointer, data_10485ed8,
                            data_10486e88, data_1013f0c8, Pointer, data_10485ed0, data_10486d38,
                            data_1013f0b8);

extern "C" bool fn_02823f74(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
