#include "botw/safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0281b660(void* p) { return true; }

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0281b7a8(void* object, unsigned flags) {
    if (object) {
        fn_0378da14(static_cast<unsigned char*>(object) + 0x40);
        fn_037b7d90(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_0281b804(void* p) { return true; }

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" unsigned char data_1013e0d0[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0281bfc0(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1013e0d0;
    }
    fn_030ea284(self, (char*)self + 32, &key);
}

extern "C" bool fn_0281c48c(void* object) { return (*(int*)((char*)object + 40)) != 1; }

extern "C" bool fn_0281cbb4(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0281cd28(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0281cd34(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0281cd40(void* p) { return false; }

extern "C" bool fn_0281cd48(void* p) { return false; }

extern "C" bool fn_0281cd50(void* p) { return true; }

extern "C" bool fn_0281cd58(void* p) { return false; }

extern "C" bool fn_0281cd60(void* p) { return false; }

extern "C" bool fn_0281cd68(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0281cecc(const void* object) {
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

extern "C" void* fn_0281ced4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0281cef4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0281cefc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_0281cf08(void* p) { return (char*)p + 16; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d2f8, data_1048d2fc, data_1013e040, Token,
                            data_10485ed8, data_10486e88, data_1013e030, Token, data_10485ed0,
                            data_10486d38, data_1013e020);

extern "C" bool fn_0281cf10(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
