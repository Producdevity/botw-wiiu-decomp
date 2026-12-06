#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02505c64(void* object, unsigned flags);

extern "C" void fn_02506cb0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02505c64, 0, 0>(object, release_flags);
}

extern "C" unsigned char data_100d2150[];

extern "C" unsigned char data_100d2140[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_025063e4(void*);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_02506f68(void* self) {
    SafeString key;
    if (true) {
        fn_025063e4(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100d2150;
        fn_030e9aa8(self, (char*)self + 60, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100d2140;
    }
    fn_030e9aa8(self, (char*)self + 68, &key);
}

extern "C" unsigned data_104ce140;

extern "C" float data_104ce144;

extern "C" float data_104ce148;

extern "C" unsigned data_104ce14c;

extern "C" const float data_100d2164;

extern "C" const float data_100d2168;

extern "C" void fn_02506fe4() {
    data_104ce140 = 0;
    data_104ce144 = data_100d2164;
    data_104ce148 = data_100d2168;
    data_104ce14c = 0x8004efu;
}

extern "C" bool fn_02507024(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02507030(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0250703c(void* p) { return false; }

extern "C" bool fn_02507044(void* p) { return false; }

extern "C" bool fn_0250704c(void* p) { return true; }

extern "C" bool fn_02507054(void* p) { return false; }

extern "C" bool fn_0250705c(void* p) { return false; }

extern "C" bool fn_02507064(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0250707c(const void* object) {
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

extern "C" void* fn_02507084(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025070a4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025070ac(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b540, data_1048b544, data_100d2130, Pointer,
                            data_1048b53c, data_1048b538, data_100d2120, Pointer, data_10485ed8,
                            data_10486e88, data_100d2110, Pointer, data_10485ed0, data_10486d38,
                            data_100d2100);

extern "C" bool fn_025070b8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
