#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0268cad8(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" unsigned char data_1010a2e8[];

extern "C" unsigned char data_1010a2f4[];

extern "C" unsigned char data_1010a300[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" void fn_0268cee8(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_1010a2f4;
            key.string = (const char*)data_1010a2e8;
            key_ref = &key;
            fn_030e9b44(self, (char*)self + 32, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9b44(self, (char*)self + 36, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1010a300;
    }
    last_ref = key_ref;
    fn_030e9b44(self, (char*)self + 40, last_ref);
}

extern "C" bool fn_0268d1a4(void* p) { return false; }

extern "C" bool fn_0268d1ac(void* p) { return false; }

extern "C" bool fn_0268d1b4(void* p) { return true; }

extern "C" bool fn_0268d1bc(void* p) { return true; }

extern "C" bool fn_0268d1c4(void* p) { return false; }

extern "C" bool fn_0268d1cc(void* p) { return false; }

extern "C" bool fn_0268d1d4(void* p) { return true; }

extern "C" int fn_0268d1ec(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0268d1f4(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0268d214(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0268d21c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c4bc, data_1048c4c0, data_1010a258, Token,
                            data_10485ed8, data_10486e88, data_1010a248, Token, data_10485ed0,
                            data_10486d38, data_1010a238);

extern "C" bool fn_0268d228(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
