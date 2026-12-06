#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

typedef int s32;

extern "C" void fn_02938210(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037d6a30(void*, int);

extern "C" void fn_0293ad0c(void* object, s32 flags) {
    if (object != 0) {
        fn_037d6a30((char*)object + 0xB0, 2);
        fn_02938210(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" unsigned char data_1016b3ec[];

extern "C" unsigned char data_1016b3d8[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0293a11c(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_0293b8a0(void* self) {
    SafeString key;
    if (true) {
        fn_0293a11c(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1016b3ec;
        fn_030e9be0(self, (char*)self + 136, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1016b3d8;
    }
    fn_030e9be0(self, (char*)self + 140, &key);
}

extern "C" bool fn_0293bb78(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0293bb84(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0293bb90(void* p) { return false; }

extern "C" bool fn_0293bb98(void* p) { return false; }

extern "C" bool fn_0293bba0(void* p) { return true; }

extern "C" bool fn_0293bba8(void* p) { return false; }

extern "C" bool fn_0293bbb0(void* p) { return false; }

extern "C" bool fn_0293bbb8(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0293bbd0(const void* object) {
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

extern "C" void* fn_0293bbd8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0293bbf8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0293bc00(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048e0a0, data_1048e0a4, data_1016b35c, Pointer,
                            data_1048e09c, data_1048e098, data_1016b324, Pointer, data_10485ed8,
                            data_10486e88, data_1016b314, Pointer, data_10485ed0, data_10486d38,
                            data_1016b304);

extern "C" bool fn_0293bc0c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
