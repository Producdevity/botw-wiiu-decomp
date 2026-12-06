#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_101514fc[];

extern "C" unsigned char data_101514ec[];

extern "C" unsigned char data_10151514[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9d18(const void*, void*, const void*);

extern "C" void fn_028986c0(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_101514ec;
            key.string = (const char*)data_101514fc;
            key_ref = &key;
            fn_030e9d18(self, (char*)self + 32, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9d18(self, (char*)self + 36, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10151514;
    }
    last_ref = key_ref;
    fn_030e9d18(self, (char*)self + 40, last_ref);
}

extern "C" unsigned data_104ec4a4;

extern "C" float data_104ec4a8;

extern "C" float data_104ec4ac;

extern "C" unsigned data_104ec4b0;

extern "C" const float data_1015153c;

extern "C" const float data_10151540;

extern "C" void fn_028988dc() {
    data_104ec4a4 = 0;
    data_104ec4a8 = data_1015153c;
    data_104ec4ac = data_10151540;
    data_104ec4b0 = 0x8004efu;
}

extern "C" bool fn_0289891c(void* p) { return false; }

extern "C" bool fn_02898924(void* p) { return false; }

extern "C" bool fn_0289892c(void* p) { return true; }

extern "C" bool fn_02898934(void* p) { return true; }

extern "C" bool fn_02898940(void* p) { return false; }

extern "C" bool fn_02898948(void* p) { return false; }

extern "C" bool fn_02898950(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0289895c(const void* object) {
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

extern "C" void* fn_02898964(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02898984(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0289898c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b1b4, data_1048b1b8, data_101514ac, Token,
                            data_10485ed8, data_10486e88, data_1015149c, Token, data_10485ed0,
                            data_10486d38, data_1015148c);

extern "C" bool fn_02898998(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
