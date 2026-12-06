#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" int fn_02871cec(void* object) {
    *(int*)((char*)object + 256) = 0;
    return 1;
}

typedef int s32;

extern "C" void fn_0339bd70(void*);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" s32 data_1014a8ec;

extern "C" void fn_02871eb4(void** object) {
    fn_0339bd70(*object);
    fn_037b8284(object, &data_1014a8ec, 0);
}

extern "C" unsigned char data_1014a944[];

extern "C" unsigned char data_1014a950[];

extern "C" unsigned char data_1014a930[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" void fn_030ea23c(void*, void*, void*);

extern "C" void fn_028725f0(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_1014a950;
            key.string = (const char*)data_1014a944;
            key_ref = &key;
            fn_030e9be0(self, (char*)self + 32, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9aa8(self, (char*)self + 36, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1014a930;
    }
    last_ref = key_ref;
    fn_030ea23c(self, (char*)self + 44, last_ref);
}

extern "C" bool fn_02872ae0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02872aec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02872af8(void* p) { return false; }

extern "C" bool fn_02872b00(void* p) { return false; }

extern "C" bool fn_02872b08(void* p) { return true; }

extern "C" bool fn_02872b10(void* p) { return false; }

extern "C" bool fn_02872b18(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02872b30(const void* object) {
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

extern "C" void* fn_02872b38(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02872b58(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02872b60(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d7b0, data_1048d7b4, data_1014a86c, Token,
                            data_10485ed8, data_10486e88, data_1014a85c, Token, data_10485ed0,
                            data_10486d38, data_1014a84c);

extern "C" bool fn_02872b70(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
