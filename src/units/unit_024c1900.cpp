#include "botw/pointer_array_accessors.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100c75d0[];

extern "C" void* fn_024c1798(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_100c75d0;
    return storage;
}

extern "C" bool fn_024c17fc(void*, void*) { return true; }

extern "C" void fn_024c18e8(void* object) {
    char* value = *(char**)object;
    *(int*)(value + 868) = (*(int*)(value + 868)) & 0xefffffff;
}

extern "C" bool fn_024c1b28(void*) { return false; }

extern "C" bool fn_024c1b30(void*) { return false; }

extern "C" bool fn_024c1b38(void* p) { return true; }

extern "C" bool fn_024c1b40(void* p) { return false; }

extern "C" bool fn_024c1b48(void* p) { return false; }

extern "C" bool fn_024c1b50(void*) { return true; }

extern "C" void fn_024c1b58(void*) {}

extern "C" int fn_024c1b68(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_024c1b70(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_024c1b90(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024c1b98(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b17c, data_1048b180, data_100c75a4, Token,
                            data_10485ed8, data_10486e88, data_100c7594, Token, data_10485ed0,
                            data_10486d38, data_100c7584);

extern "C" bool fn_024c1ba4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
