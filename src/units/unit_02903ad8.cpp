#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02903798(void*) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_101600d8[];

extern "C" void* fn_029037b0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_101600d8;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02903814(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02903868(void*, void*) { return true; }

extern "C" void fn_02903ad0(void*) {}

extern "C" unsigned data_104f01cc;

extern "C" float data_104f01d0;

extern "C" float data_104f01d4;

extern "C" unsigned data_104f01d8;

extern "C" const float data_101600d0;

extern "C" const float data_101600d4;

extern "C" void fn_02903ad8() {
    data_104f01cc = 0;
    data_104f01d0 = data_101600d0;
    data_104f01d4 = data_101600d4;
    data_104f01d8 = 0x8004efu;
}

extern "C" bool fn_02903b18(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02903b24(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02903b30(void*) { return false; }

extern "C" bool fn_02903b38(void*) { return false; }

extern "C" bool fn_02903b40(void* p) { return true; }

extern "C" bool fn_02903b48(void* p) { return false; }

extern "C" bool fn_02903b50(void* p) { return false; }

extern "C" bool fn_02903b58(void*) { return true; }

extern "C" void fn_02903b60(void*) {}

extern "C" int fn_02903b70(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02903b78(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02903b98(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02903ba0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048dcd4, data_1048dcd8, data_10160048, Token,
                            data_10485ed8, data_10486e88, data_10160038, Token, data_10485ed0,
                            data_10486d38, data_10160028);

extern "C" bool fn_02903bac(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
