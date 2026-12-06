#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10135630[];

extern "C" void* fn_027e232c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_10135630;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_027e239c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_027e23f0(void*, void*) { return true; }

extern "C" const float data_101355a8;

extern "C" bool fn_027e23f8(char* self, char* other) {
    return *(float*)(other + 20) < data_101355a8;
}

extern "C" void fn_027e2b00(void*) {}

extern "C" unsigned char data_10135610[];

extern "C" unsigned char data_10135618[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ea0cc(void*, void*, void*);

extern "C" void fn_030ea23c(void*, void*, void*);

extern "C" void fn_027e2b04(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10135610;
        fn_030ea0cc(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10135618;
    }
    fn_030ea23c(self, (char*)self + 36, &key);
}

extern "C" bool fn_027e2cd8(void*) { return false; }

extern "C" bool fn_027e2ce0(void*) { return false; }

extern "C" bool fn_027e2ce8(void* p) { return true; }

extern "C" bool fn_027e2cf0(void* p) { return false; }

extern "C" bool fn_027e2cf8(void* p) { return false; }

extern "C" bool fn_027e2d00(void*) { return true; }

extern "C" void fn_027e2d08(void*) {}

extern "C" int fn_027e2d18(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_027e2d20(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_027e2d40(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027e2d48(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048cf74, data_1048cf78, data_10135598, Token,
                            data_10485ed8, data_10486e88, data_10135588, Token, data_10485ed0,
                            data_10486d38, data_10135578);

extern "C" bool fn_027e2d54(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
