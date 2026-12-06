#include "botw/safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_10132e94[];

extern "C" unsigned char data_10132ea8[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_027c4c94(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_027cfd24(void* self) {
    SafeString key;
    if (true) {
        fn_027c4c94(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10132e94;
        fn_030e9be0(self, (char*)self + 76, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10132ea8;
    }
    fn_030e9be0(self, (char*)self + 80, &key);
}

extern "C" bool fn_027d017c(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_027d02f0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027d02fc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027d0308(void* p) { return false; }

extern "C" bool fn_027d0310(void* p) { return true; }

extern "C" bool fn_027d0318(void* p) { return false; }

extern "C" bool fn_027d0320(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_027d0480(const void* object) {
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

extern "C" void* fn_027d0488(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027d04a8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027d04b0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048cef4, data_1048cef0, data_10132c00, Pointer,
                            data_1048ceb4, data_1048ceb0, data_10132bc0, Pointer, data_10485ed8,
                            data_10486e88, data_10132bb0, Pointer, data_10485ed0, data_10486d38,
                            data_10132ba0);

extern "C" bool fn_027d04bc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
