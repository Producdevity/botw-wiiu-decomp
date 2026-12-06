#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_027808c0(void* object, unsigned flags);

extern "C" void fn_0277ff98(void* object, unsigned flags) {
    teardown::destroy<fn_027808c0, 0, 0>(object, flags);
}

extern "C" unsigned char data_1012b7cc[];

extern "C" unsigned char data_1012b7d8[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02780ac4(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_027801f0(void* self) {
    SafeString key;
    if (true) {
        fn_02780ac4(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1012b7cc;
        fn_030e9be0(self, (char*)self + 620, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1012b7d8;
    }
    fn_030e9be0(self, (char*)self + 624, &key);
}

extern "C" bool fn_027804c8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027804d4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027804e0(void* p) { return false; }

extern "C" bool fn_027804e8(void* p) { return false; }

extern "C" bool fn_027804f0(void* p) { return true; }

extern "C" bool fn_027804f8(void* p) { return false; }

extern "C" bool fn_02780500(void* p) { return false; }

extern "C" bool fn_02780508(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02780520(const void* object) {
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

extern "C" void* fn_02780528(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02780548(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02780550(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048cd98, data_1048cd9c, data_1012b7ac, Pointer,
                            data_1048b82c, data_1048b828, data_1012b79c, Pointer, data_10485ed8,
                            data_10486e88, data_1012b78c, Pointer, data_10485ed0, data_10486d38,
                            data_1012b77c);

extern "C" bool fn_0278055c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
