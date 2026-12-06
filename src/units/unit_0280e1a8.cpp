#include "botw/safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_1013bc80[];

extern "C" unsigned char data_1013bc8c[];

extern "C" unsigned char data_1013bc9c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_027fea3c(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" void fn_030ea23c(void*, void*, void*);

extern "C" void fn_0280e084(void* self) {
    SafeString key;
    if (true) {
        if (true) {
            fn_027fea3c(self);
            key.vtable = &data_10263910;
            key.string = (const char*)data_1013bc80;
            fn_030e9b44(self, (char*)self + 80, &key);
            key.vtable = &data_10263910;
            key.string = (const char*)data_1013bc8c;
        }
        fn_030e9be0(self, (char*)self + 84, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1013bc80;
        key.string = (const char*)data_1013bc9c;
    }
    fn_030ea23c(self, (char*)self + 88, &key);
}

extern "C" unsigned data_104e74bc;

extern "C" float data_104e74c0;

extern "C" float data_104e74c4;

extern "C" unsigned data_104e74c8;

extern "C" const float data_1013bcb4;

extern "C" const float data_1013bcb8;

extern "C" void fn_0280e1a8() {
    data_104e74bc = 0;
    data_104e74c0 = data_1013bcb4;
    data_104e74c4 = data_1013bcb8;
    data_104e74c8 = 0x8004efu;
}

extern "C" bool fn_0280e1e8(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0280e35c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0280e368(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0280e374(void* p) { return false; }

extern "C" bool fn_0280e37c(void* p) { return false; }

extern "C" bool fn_0280e384(void* p) { return true; }

extern "C" bool fn_0280e38c(void* p) { return false; }

extern "C" bool fn_0280e394(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0280e644(const void* object) {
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

extern "C" void* fn_0280e64c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0280e66c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0280e674(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_0280e680(void* p) { return (char*)p + 16; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d2c8, data_1048d2cc, data_1013bc08, Pointer,
                            data_1048d0d8, data_1048d0dc, data_1013bbb8, Pointer, data_10485ed8,
                            data_10486e88, data_1013bba8, Pointer, data_10485ed0, data_10486d38,
                            data_1013bb98);

extern "C" bool fn_0280e688(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
