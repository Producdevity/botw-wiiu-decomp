#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02895838(void*, const void*);

extern "C" unsigned char data_10145ad8[];

extern "C" void* fn_0284e6d4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(48);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02895838(storage, a);
    *(const void**)((char*)storage + 12) = data_10145ad8;
    *(unsigned*)((char*)storage + 40) = 0;
    *(unsigned*)((char*)storage + 44) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0284e744(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0284e798(void*, void*) { return true; }

extern "C" void fn_0284e994(void*) {}

extern "C" unsigned char data_10145abc[];

extern "C" unsigned char data_10145ac4[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02895bcc(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_0284e998(void* self) {
    SafeString key;
    if (true) {
        fn_02895bcc(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10145abc;
        fn_030e9be0(self, (char*)self + 40, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10145ac4;
    }
    fn_030e9d18(self, (char*)self + 44, &key);
}

extern "C" bool fn_0284eb60(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0284eb6c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0284eb78(void*) { return false; }

extern "C" bool fn_0284eb80(void*) { return false; }

extern "C" bool fn_0284eb88(void* p) { return true; }

extern "C" bool fn_0284eb90(void* p) { return false; }

extern "C" bool fn_0284eb98(void* p) { return false; }

extern "C" bool fn_0284eba0(void*) { return true; }

extern "C" void fn_0284eba8(void*) {}

extern "C" int fn_0284ebb8(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0284ebc0(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0284ebe0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0284ebe8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d660, data_1048d664, data_10145a88, Pointer,
                            data_1048d658, data_1048d65c, data_10145a78, Pointer, data_10485ed8,
                            data_10486e88, data_10145a68, Pointer, data_10485ed0, data_10486d38,
                            data_10145a58);

extern "C" bool fn_0284ebf4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
