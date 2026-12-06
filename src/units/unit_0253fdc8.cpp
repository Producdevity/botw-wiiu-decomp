#include "botw/safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/lookup_scalar.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_100d9efc[];

extern "C" unsigned char data_100d9f0c[];

extern "C" unsigned char data_100d9f1c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0297d4a4(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" void fn_0253f9bc(void* self) {
    SafeString key;
    if (true) {
        if (true) {
            fn_0297d4a4(self);
            key.vtable = &data_10263910;
            key.string = (const char*)data_100d9efc;
            fn_030e9b44(self, (char*)self + 192, &key);
            key.vtable = &data_10263910;
            key.string = (const char*)data_100d9f0c;
        }
        fn_030e9be0(self, (char*)self + 196, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100d9efc;
        key.string = (const char*)data_100d9f1c;
    }
    fn_030e9be0(self, (char*)self + 200, &key);
}

extern "C" bool fn_02540010(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02540078(void* owner, const unsigned char* input, const void* key) {
    return lookup_copy::store_scalar<4>(owner, input, key);
}

extern "C" bool fn_025400cc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025400d8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025400e4(void* p) { return false; }

extern "C" bool fn_025400ec(void* p) { return false; }

extern "C" bool fn_025400f4(void* p) { return true; }

extern "C" bool fn_025400fc(void* p) { return false; }

extern "C" bool fn_02540104(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_025403b4(const void* object) {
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

extern "C" void* fn_025403bc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025403dc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025403e4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" unsigned char fn_025403f0(void* p) { return *((unsigned char*)p + 149); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b7d0, data_1048b7cc, data_100d9e8c, Pointer,
                            data_1048a784, data_1048b7c8, data_100d9e7c, Pointer, data_10485ed8,
                            data_10486e88, data_100d9e6c, Pointer, data_10485ed0, data_10486d38,
                            data_100d9e5c);

extern "C" bool fn_025403f8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
