#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02787c3c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" int fn_02787c90() { return 1; }

extern "C" unsigned char data_1012c81c[];

extern "C" unsigned char data_1012c814[];

extern "C" unsigned char data_1012c828[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" bool fn_030e9d18(const void*, void*, const void*);

extern "C" void fn_02787fa4(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_1012c814;
            key.string = (const char*)data_1012c81c;
            key_ref = &key;
            fn_030e9b44(self, (char*)self + 32, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9be0(self, (char*)self + 36, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1012c828;
    }
    last_ref = key_ref;
    fn_030e9d18(self, (char*)self + 40, last_ref);
}

extern "C" float fn_02b6bce4(void*, void*);

namespace {
struct OwnerKeyBaseSource {
    void* owner;
    char unknown_4[0x1C];
    void** key;
    float* base;
};
} // namespace

extern "C" float fn_02788038(void* object) {

    return *static_cast<OwnerKeyBaseSource*>(object)->base +
           fn_02b6bce4(static_cast<OwnerKeyBaseSource*>(object)->owner,
                       *static_cast<OwnerKeyBaseSource*>(object)->key);
}

extern "C" bool fn_027880d0(void* p) { return false; }

extern "C" bool fn_027880d8(void* p) { return false; }

extern "C" bool fn_027880e0(void* p) { return true; }

extern "C" bool fn_027880e8(void* p) { return false; }

extern "C" bool fn_027880f0(void* p) { return false; }

extern "C" bool fn_027880f8(void* p) { return true; }

extern "C" int fn_02788110(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02788118(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02788138(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02788140(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048cba8, data_1048cbac, data_1012c7d4, Token,
                            data_10485ed8, data_10486e88, data_1012c7c4, Token, data_10485ed0,
                            data_10486d38, data_1012c7b4);

extern "C" bool fn_0278814c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
