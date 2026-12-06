#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02966288(void* object, unsigned flags);

extern "C" void fn_0261dbf4(void* object, unsigned flags) {
    teardown::destroy<fn_02966288, 0, 0>(object, flags);
}

extern "C" unsigned char data_100f88ac[];

extern "C" unsigned char data_100f88bc[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0296693c(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_0261de50(void* self) {
    SafeString key;
    if (true) {
        fn_0296693c(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100f88ac;
        fn_030e9be0(self, (char*)self + 56, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100f88bc;
    }
    fn_030e9be0(self, (char*)self + 60, &key);
}

extern "C" unsigned data_104d6ea8;

extern "C" float data_104d6eac;

extern "C" float data_104d6eb0;

extern "C" unsigned data_104d6eb4;

extern "C" const float data_100f88cc;

extern "C" const float data_100f88d0;

extern "C" void fn_0261decc() {
    data_104d6ea8 = 0;
    data_104d6eac = data_100f88cc;
    data_104d6eb0 = data_100f88d0;
    data_104d6eb4 = 0x8004efu;
}

extern "C" bool fn_0261df0c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0261df18(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0261df24(void* p) { return false; }

extern "C" bool fn_0261df2c(void* p) { return false; }

extern "C" bool fn_0261df34(void* p) { return true; }

extern "C" bool fn_0261df3c(void* p) { return false; }

extern "C" bool fn_0261df44(void* p) { return false; }

extern "C" bool fn_0261df4c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0261df64(const void* object) {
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

extern "C" void* fn_0261df6c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0261df8c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0261df94(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048bff4, data_1048bff8, data_100f8880, Pointer,
                            data_1048ba2c, data_1048ba28, data_100f8870, Pointer, data_10485ed8,
                            data_10486e88, data_100f8860, Pointer, data_10485ed0, data_10486d38,
                            data_100f8850);

extern "C" bool fn_0261dfa0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
