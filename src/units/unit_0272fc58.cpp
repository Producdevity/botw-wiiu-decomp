#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

typedef int s32;

extern "C" void fn_0272f7c4(void*);

extern "C" int fn_034cc2f8(void*, void*);

namespace {
struct Object {
    char unknown_0[0x20];
    s32 value;
};
} // namespace

extern "C" s32 fn_0272f9c4(void* object) {
    s32 key = 0xF;

    ((Object*)object)->value = fn_034cc2f8(0, &key);
    fn_0272f7c4(object);
    return 1;
}

extern "C" void fn_0272fbe0(void*) {}

extern "C" unsigned char data_1011f8c0[];

extern "C" unsigned char data_1011f8d0[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

extern "C" void fn_030ea084(void*, void*, void*);

extern "C" void fn_0272fbe4(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1011f8c0;
        fn_030e9ff4(self, (char*)self + 36, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1011f8d0;
    }
    fn_030ea084(self, (char*)self + 40, &key);
}

extern "C" unsigned data_104e1ae0;

extern "C" float data_104e1ae4;

extern "C" float data_104e1ae8;

extern "C" unsigned data_104e1aec;

extern "C" const float data_1011f8e0;

extern "C" const float data_1011f8e4;

extern "C" void fn_0272fc58() {
    data_104e1ae0 = 0;
    data_104e1ae4 = data_1011f8e0;
    data_104e1ae8 = data_1011f8e4;
    data_104e1aec = 0x8004efu;
}

extern "C" bool fn_0272fc98(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0272fca4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0272fcb0(void*) { return false; }

extern "C" bool fn_0272fcb8(void*) { return false; }

extern "C" bool fn_0272fcc0(void* p) { return true; }

extern "C" bool fn_0272fcc8(void* p) { return false; }

extern "C" bool fn_0272fcd0(void* p) { return false; }

extern "C" bool fn_0272fcd8(void*) { return true; }

extern "C" void fn_0272fce0(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0272fcf0(const void* object) {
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

extern "C" void* fn_0272fcf8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0272fd18(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0272fd20(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ca4c, data_1048ca48, data_1011f888, Token,
                            data_10485ed8, data_10486e88, data_1011f878, Token, data_10485ed0,
                            data_10486d38, data_1011f868);

extern "C" bool fn_0272fd2c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
