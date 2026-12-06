#include "botw/pointer_array_accessors.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" unsigned char data_101781e0[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_029abc7c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101781e0;
    }
    fn_030ea284(self, (char*)self + 32, &key);
}

extern "C" bool fn_029abfb8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_029abfc4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_029abfd0(void* p) { return false; }

extern "C" bool fn_029abfd8(void* p) { return false; }

extern "C" bool fn_029abfe0(void* p) { return true; }

extern "C" bool fn_029abfe8(void* p) { return false; }

extern "C" bool fn_029abff0(void* p) { return true; }

extern "C" int fn_029ac008(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_029ac010(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_029ac030(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_029ac038(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e3d0, data_1048e3d4, data_1017811c, Token,
                            data_10485ed8, data_10486e88, data_1017810c, Token, data_10485ed0,
                            data_10486d38, data_101780fc);

extern "C" bool fn_029ac058(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
