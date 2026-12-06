#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10148c3c[];

extern "C" void* fn_028627e0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_10148c3c;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02862844(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02862898(void*, void*) { return true; }

extern "C" void fn_028628a0(void*);

extern "C" void fn_028628b0(void*);

extern "C" void fn_028628c0(void*);

extern "C" int fn_0339a0d0(void*);

extern "C" int fn_0339a0e0(void*);

extern "C" int fn_0379a9ac(void*);

extern "C" void fn_028628d0(void** object) {
    void* owner = *object;
    if (fn_0379a9ac(owner) != 0) {
        fn_028628a0(object);
        return;
    }
    if ((fn_0339a0e0(owner) != 0) && (fn_0339a0d0(owner) == 0)) {
        fn_028628c0(object);
        return;
    }
    fn_028628b0(object);
}

extern "C" void fn_02862bc4(void*) {}

extern "C" unsigned data_104ea0cc;

extern "C" float data_104ea0d0;

extern "C" float data_104ea0d4;

extern "C" unsigned data_104ea0d8;

extern "C" const float data_10148c34;

extern "C" const float data_10148c38;

extern "C" void fn_02862bcc() {
    data_104ea0cc = 0;
    data_104ea0d0 = data_10148c34;
    data_104ea0d4 = data_10148c38;
    data_104ea0d8 = 0x8004efu;
}

extern "C" bool fn_02862c0c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02862c18(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02862c24(void*) { return false; }

extern "C" bool fn_02862c2c(void*) { return false; }

extern "C" bool fn_02862c34(void* p) { return true; }

extern "C" bool fn_02862c3c(void* p) { return false; }

extern "C" bool fn_02862c44(void* p) { return false; }

extern "C" bool fn_02862c4c(void*) { return true; }

extern "C" void fn_02862c54(void*) {}

extern "C" int fn_02862c64(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02862c6c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02862c8c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02862c94(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d760, data_1048d764, data_10148bb4, Token,
                            data_10485ed8, data_10486e88, data_10148ba4, Token, data_10485ed0,
                            data_10486d38, data_10148b94);

extern "C" bool fn_02862ca0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
