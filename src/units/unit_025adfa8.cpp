#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_025ad930(void* p) { return (char*)p + 16; }

extern "C" unsigned char data_100eb1e4[];

extern "C" unsigned char data_100eb1f4[];

extern "C" unsigned char data_100eb200[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" void fn_025ade38(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_100eb1f4;
            key.string = (const char*)data_100eb1e4;
            key_ref = &key;
            fn_030e9b44(self, (char*)self + 32, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9be0(self, (char*)self + 36, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100eb200;
    }
    last_ref = key_ref;
    fn_030ea284(self, (char*)self + 40, last_ref);
}

extern "C" bool fn_025ae008(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025ae014(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025ae020(void* p) { return false; }

extern "C" bool fn_025ae028(void* p) { return false; }

extern "C" bool fn_025ae030(void* p) { return true; }

extern "C" bool fn_025ae038(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_025ae050(const void* object) {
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

extern "C" void* fn_025ae058(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025ae078(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025ae080(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bcd8, data_1048bcdc, data_100eb170, Token,
                            data_10485ed8, data_10486e88, data_100eb160, Token, data_10485ed0,
                            data_10486d38, data_100eb150);

extern "C" bool fn_025ae08c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
