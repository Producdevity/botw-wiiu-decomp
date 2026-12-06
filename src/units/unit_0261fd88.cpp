#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" void* fn_0308e578(unsigned size);

extern "C" int data_100f8cac;

namespace {
struct Triple {
    int first;
    int second;
    int third;
};

struct ListSlotOwner {
    char unknown_0[0xC];
    int* vtable;
    char unknown_10[0x10];
    Triple list;
    int flag;
};
} // namespace

extern "C" void* fn_0261f778(void* self, const void* source) {
    if (self != 0 || (self = fn_0308e578(0x30)) != 0) {
        fn_037b7cf0(self, source);
        Triple* list = &static_cast<ListSlotOwner*>(self)->list;
        static_cast<ListSlotOwner*>(self)->vtable = &data_100f8cac;
        if (list != 0 || (list = (Triple*)fn_0308e578(sizeof(Triple))) != 0) {
            list->first = 0;
            list->second = 0;
            list->third = 0;
        }
        static_cast<ListSlotOwner*>(self)->flag = 0;
    }
    return self;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0261f808(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0261f85c(void* p) { return true; }

extern "C" unsigned char data_100f8c88[];

extern "C" unsigned char data_100f8c94[];

extern "C" unsigned char data_100f8c80[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" void fn_0261fcf4(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_100f8c94;
            key.string = (const char*)data_100f8c88;
            key_ref = &key;
            fn_030e9b44(self, (char*)self + 32, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9b44(self, (char*)self + 36, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100f8c80;
    }
    last_ref = key_ref;
    fn_030e9be0(self, (char*)self + 40, last_ref);
}

extern "C" bool fn_0261fddc(void* p) { return false; }

extern "C" bool fn_0261fde4(void* p) { return false; }

extern "C" bool fn_0261fdec(void* p) { return true; }

extern "C" bool fn_0261fdf4(void* p) { return false; }

extern "C" bool fn_0261fdfc(void* p) { return false; }

extern "C" bool fn_0261fe04(void* p) { return true; }

extern "C" int fn_0261fe1c(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0261fe24(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0261fe44(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0261fe4c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c008, data_1048c004, data_100f8c3c, Token,
                            data_10485ed8, data_10486e88, data_100f8c2c, Token, data_10485ed0,
                            data_10486d38, data_100f8c1c);

extern "C" bool fn_0261fe58(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
