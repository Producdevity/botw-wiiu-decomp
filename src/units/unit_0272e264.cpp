#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_1011f4ec[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_0272e224(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1011f4ec;
    }
    fn_030e9d18(self, (char*)self + 32, &key);
}

extern "C" bool fn_0272e598(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0272e5a4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0272e5b0(void* p) { return false; }

extern "C" bool fn_0272e5b8(void* p) { return false; }

extern "C" bool fn_0272e5c0(void* p) { return true; }

extern "C" bool fn_0272e5c8(void* p) { return true; }

extern "C" bool fn_0272e5d0(void* p) { return false; }

extern "C" bool fn_0272e5d8(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0272e5f0(const void* object) {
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

extern "C" void* fn_0272e5f8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0272e618(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0272e620(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ca3c, data_1048ca38, data_1011f3ac, Token,
                            data_10485ed8, data_10486e88, data_1011f39c, Token, data_10485ed0,
                            data_10486d38, data_1011f38c);

extern "C" bool fn_0272e630(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
