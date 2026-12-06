#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0267d10c(void* context);

extern "C" int fn_0267d1f4(void* context) {
    fn_0267d10c(context);
    return true;
}

extern "C" void fn_0294f720(void*, int, void*);

namespace {
struct Target {
    char unknown_0[0xE8];
    void* const* vtable;
};
} // namespace

extern "C" void fn_0267d218(void** object) {
    Target* target = (Target*)*object;
    ((int (*)(void*))target->vtable[255])(target);
    fn_0294f720(*object, 4, (char*)object + 0x54);
}

extern "C" unsigned char data_10108044[];

extern "C" unsigned char data_1010805c[];

extern "C" unsigned char data_10108028[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" void fn_030ea164(void*, void*, void*);

extern "C" void fn_0267db2c(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_1010805c;
            key.string = (const char*)data_10108044;
            key_ref = &key;
            fn_030e9aa8(self, (char*)self + 32, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9b44(self, (char*)self + 40, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10108028;
    }
    last_ref = key_ref;
    fn_030ea164(self, (char*)self + 44, last_ref);
}

extern "C" bool fn_0267df0c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0267df18(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0267df24(void* p) { return false; }

extern "C" bool fn_0267df2c(void* p) { return false; }

extern "C" bool fn_0267df34(void* p) { return true; }

extern "C" bool fn_0267df3c(void* p) { return false; }

extern "C" bool fn_0267df44(void* p) { return false; }

extern "C" bool fn_0267df4c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0267df64(const void* object) {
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

extern "C" void* fn_0267df6c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0267df8c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0267df94(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c454, data_1048c458, data_10107f58, Token,
                            data_10485ed8, data_10486e88, data_10107f20, Token, data_10485ed0,
                            data_10486d38, data_10107f10);

extern "C" bool fn_0267dfa0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
