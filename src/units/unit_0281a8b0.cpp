#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_028154e0(void* object, unsigned flags);

extern "C" void fn_02819fb0(void* object, unsigned flags) {
    teardown::destroy<fn_028154e0, 0, 0>(object, flags);
}

extern "C" unsigned char data_1013dc3c[];

extern "C" unsigned char data_1013dc54[];

extern "C" unsigned char data_1013dc34[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_028162a4(void*);

extern "C" void fn_030ea23c(void*, void*, void*);

extern "C" void fn_030ea1f4(void*, void*, void*);

extern "C" void fn_0281a814(void* self) {
    SafeString key;
    if (true) {
        if (true) {
            fn_028162a4(self);
            key.vtable = &data_10263910;
            key.string = (const char*)data_1013dc3c;
            fn_030ea23c(self, (char*)self + 108, &key);
            key.vtable = &data_10263910;
            key.string = (const char*)data_1013dc54;
        }
        fn_030ea1f4(self, (char*)self + 112, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1013dc3c;
        key.string = (const char*)data_1013dc34;
    }
    fn_030ea1f4(self, (char*)self + 116, &key);
}

extern "C" bool fn_0281a924(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0281a930(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0281a93c(void* p) { return false; }

extern "C" bool fn_0281a944(void* p) { return false; }

extern "C" bool fn_0281a94c(void* p) { return true; }

extern "C" bool fn_0281a954(void* p) { return false; }

extern "C" bool fn_0281a95c(void* p) { return false; }

extern "C" bool fn_0281a964(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0281a97c(const void* object) {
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

extern "C" void* fn_0281a984(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0281a9a4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0281a9ac(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d34c, data_1048d348, data_1013dbc8, Pointer,
                            data_1048d334, data_1048d330, data_1013dbb8, Pointer, data_10485ed8,
                            data_10486e88, data_1013dba8, Pointer, data_10485ed0, data_10486d38,
                            data_1013db98);

extern "C" bool fn_0281a9e0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
