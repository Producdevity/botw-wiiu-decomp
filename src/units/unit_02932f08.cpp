#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10169a10[];

extern "C" void* fn_029326e0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_10169a10;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = -1;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02932754(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_029327a8(void*, void*) { return true; }

extern "C" void fn_02932eb8(void* object) { *(unsigned char*)(*(char**)((char*)object + 32)) = 0; }

extern "C" void fn_030ea23c(void*, void*, void*);

extern "C" unsigned char data_101699ec[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02932ec8(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101699ec;
    }
    fn_030ea23c(self, (char*)self + 32, &key);
}

extern "C" bool fn_02932f5c(void*) { return false; }

extern "C" bool fn_02932f64(void*) { return false; }

extern "C" bool fn_02932f6c(void* p) { return true; }

extern "C" bool fn_02932f74(void* p) { return false; }

extern "C" bool fn_02932f7c(void* p) { return false; }

extern "C" bool fn_02932f84(void*) { return true; }

extern "C" void fn_02932f8c(void*) {}

extern "C" int fn_02932f9c(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02932fa4(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02932fc4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02932fcc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048dfb8, data_1048dfbc, data_1016993c, Token,
                            data_10485ed8, data_10486e88, data_1016992c, Token, data_10485ed0,
                            data_10486d38, data_1016991c);

extern "C" bool fn_02932fd8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
