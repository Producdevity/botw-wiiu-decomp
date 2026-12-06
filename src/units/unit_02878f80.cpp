#include "botw/pointer_array_accessors.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02878cb0(void* p) { return true; }

extern "C" unsigned char data_1014bc54[];

extern "C" unsigned char data_1014bc60[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

extern "C" void fn_030ea0cc(void*, void*, void*);

extern "C" void fn_02878f0c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1014bc54;
        fn_030e9ff4(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1014bc60;
    }
    fn_030ea0cc(self, (char*)self + 36, &key);
}

extern "C" unsigned data_104eadb4;

extern "C" float data_104eadb8;

extern "C" float data_104eadbc;

extern "C" unsigned data_104eadc0;

extern "C" const float data_1014bc7c;

extern "C" const float data_1014bc80;

extern "C" void fn_02878f80() {
    data_104eadb4 = 0;
    data_104eadb8 = data_1014bc7c;
    data_104eadbc = data_1014bc80;
    data_104eadc0 = 0x8004efu;
}

extern "C" bool fn_02878fc0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02878fcc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02878fd8(void* p) { return false; }

extern "C" bool fn_02878fe0(void* p) { return false; }

extern "C" bool fn_02878fe8(void* p) { return true; }

extern "C" bool fn_02878ff0(void* p) { return false; }

extern "C" bool fn_02878ff8(void* p) { return false; }

extern "C" bool fn_02879000(void* p) { return true; }

extern "C" int fn_02879018(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02879020(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02879040(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02879048(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d7f8, data_1048d7fc, data_1014bbec, Token,
                            data_10485ed8, data_10486e88, data_1014bbdc, Token, data_10485ed0,
                            data_10486d38, data_1014bbcc);

extern "C" bool fn_02879054(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
