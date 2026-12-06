#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_100e75b0[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ea0cc(void*, void*, void*);

extern "C" void fn_0258e5ec(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100e75b0;
    }
    fn_030ea0cc(self, (char*)self + 32, &key);
}

extern "C" bool fn_0258e878(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0258e884(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0258e890(void* p) { return false; }

extern "C" bool fn_0258e898(void* p) { return false; }

extern "C" bool fn_0258e8a0(void* p) { return true; }

extern "C" bool fn_0258e8a8(void* p) { return false; }

extern "C" bool fn_0258e8b0(void* p) { return false; }

extern "C" bool fn_0258e8b8(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0258e8d0(const void* object) {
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

extern "C" void* fn_0258e8d8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0258e8f8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0258e900(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bc00, data_1048bc04, data_100e7528, Token,
                            data_10485ed8, data_10486e88, data_100e7518, Token, data_10485ed0,
                            data_10486d38, data_100e7508);

extern "C" bool fn_0258e90c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
