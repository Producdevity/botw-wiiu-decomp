#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_028506b8(void* object, unsigned flags);

extern "C" void fn_02851b44(void* object, unsigned flags) {
    teardown::destroy<fn_028506b8, 0, 0>(object, flags);
}

extern "C" unsigned char data_101464c8[];

extern "C" unsigned char data_101464d0[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_028508e0(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02851b98(void* self) {
    SafeString key;
    if (true) {
        fn_028508e0(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101464c8;
        fn_030e9be0(self, (char*)self + 48, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101464d0;
    }
    fn_030e9be0(self, (char*)self + 52, &key);
}

extern "C" bool fn_02852068(void* p) { return false; }

extern "C" bool fn_02852070(void* p) { return false; }

extern "C" bool fn_02852078(void* p) { return true; }

extern "C" bool fn_02852080(void* p) { return false; }

extern "C" bool fn_02852088(void* p) { return false; }

extern "C" bool fn_02852090(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_028520a8(const void* object) {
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

extern "C" void* fn_028520b0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028520d0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028520d8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b250, data_1048b24c, data_101464b8, Pointer,
                            data_1048b248, data_1048b244, data_101464a8, Pointer, data_10485ed8,
                            data_10486e88, data_10146498, Pointer, data_10485ed0, data_10486d38,
                            data_10146488);

extern "C" bool fn_028521ac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
