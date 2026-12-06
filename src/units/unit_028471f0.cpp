#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02846164(void* p) { return true; }

extern "C" unsigned char data_10144300[];

extern "C" unsigned char data_101442e0[];

extern "C" unsigned char data_101442f0[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" void fn_030ea03c(void*, void*, void*);

extern "C" void fn_02846d1c(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_101442e0;
            key.string = (const char*)data_10144300;
            key_ref = &key;
            fn_030e9aa8(self, (char*)self + 32, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9aa8(self, (char*)self + 40, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101442f0;
    }
    last_ref = key_ref;
    fn_030ea03c(self, (char*)self + 48, last_ref);
}

extern "C" bool fn_02847350(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0284735c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02847368(void* p) { return false; }

extern "C" bool fn_02847370(void* p) { return false; }

extern "C" bool fn_02847378(void* p) { return true; }

extern "C" bool fn_02847380(void* p) { return false; }

extern "C" bool fn_02847388(void* p) { return false; }

extern "C" bool fn_02847390(void* p) { return true; }

extern "C" unsigned fn_028473a8(void* p) { return *(unsigned*)((char*)p + 24); }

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

extern "C" void* fn_028473b0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028473d0(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d5f8, data_1048d5fc, data_101442b0, Token,
                            data_10485ed8, data_10486e88, data_101442a0, Token, data_10485ed0,
                            data_10486d38, data_10144290);

extern "C" bool fn_028473e4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
