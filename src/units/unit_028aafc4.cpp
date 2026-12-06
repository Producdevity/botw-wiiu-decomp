#include "botw/pointer_array_accessors.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_028aa468(void* p) { return true; }

extern "C" unsigned char data_10154aa8[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_028aaf84(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10154aa8;
    }
    fn_030e9b44(self, (char*)self + 32, &key);
}

extern "C" bool fn_028ab3e0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028ab3ec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028ab3f8(void* p) { return false; }

extern "C" bool fn_028ab400(void* p) { return false; }

extern "C" bool fn_028ab408(void* p) { return true; }

extern "C" bool fn_028ab410(void* p) { return false; }

extern "C" bool fn_028ab418(void* p) { return false; }

extern "C" bool fn_028ab420(void* p) { return true; }

extern "C" int fn_028ab438(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_028ab440(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_028ab460(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028ab468(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048dab8, data_1048dabc, data_10154938, Token,
                            data_10485ed8, data_10486e88, data_10154928, Token, data_10485ed0,
                            data_10486d38, data_10154918);

extern "C" bool fn_028ab474(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
