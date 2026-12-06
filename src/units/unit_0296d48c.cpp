#include "botw/pointer_array_accessors.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030ea03c(void*, void*, void*);

extern "C" unsigned char data_101707a0[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0296d2cc(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101707a0;
    }
    fn_030ea03c(self, (char*)self + 32, &key);
}

extern "C" bool fn_0296d4cc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0296d4d8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0296d4e4(void* p) { return false; }

extern "C" bool fn_0296d4ec(void* p) { return false; }

extern "C" bool fn_0296d4f4(void* p) { return true; }

extern "C" bool fn_0296d4fc(void* p) { return false; }

extern "C" bool fn_0296d504(void* p) { return false; }

extern "C" bool fn_0296d50c(void* p) { return true; }

extern "C" int fn_0296d524(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0296d52c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0296d54c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0296d554(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e214, data_1048e218, data_1017070c, Token,
                            data_10485ed8, data_10486e88, data_101706fc, Token, data_10485ed0,
                            data_10486d38, data_101706ec);

extern "C" bool fn_0296d560(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
