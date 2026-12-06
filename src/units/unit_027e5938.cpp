#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_10136310;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_027e5590(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(44);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = &data_10136310;
    *(int*)((char*)storage + 32) = 0;
    void* field = (char*)storage + 32;
    void* member = (char*)field + 4;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_027e5630(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_027e5684(void* p) { return true; }

extern "C" unsigned char data_101362dc[];

extern "C" unsigned char data_101362f0[];

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_027e58c4(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101362dc;
        fn_030e9d18(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101362f0;
    }
    fn_030e9aa8(self, (char*)self + 36, &key);
}

extern "C" bool fn_027e5b60(void* p) { return false; }

extern "C" bool fn_027e5b68(void* p) { return false; }

extern "C" bool fn_027e5b70(void* p) { return true; }

extern "C" bool fn_027e5b78(void* p) { return false; }

extern "C" bool fn_027e5b80(void* p) { return false; }

extern "C" bool fn_027e5b88(void* p) { return true; }

extern "C" int fn_027e5ba0(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_027e5ba8(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_027e5bc8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027e5bd0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048cfcc, data_1048cfd0, data_1013624c, Token,
                            data_10485ed8, data_10486e88, data_1013623c, Token, data_10485ed0,
                            data_10486d38, data_1013622c);

extern "C" bool fn_027e5bdc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
