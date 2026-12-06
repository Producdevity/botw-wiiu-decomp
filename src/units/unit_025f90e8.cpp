#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025f8c24(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100f3198[];

extern "C" void* fn_025f8c78(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_100f3198;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_025f8ce8(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_025f8d3c(void*, void*) { return true; }

extern "C" void fn_025f9070(void*) {}

extern "C" unsigned char data_100f316c[];

extern "C" unsigned char data_100f317c[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_025f9074(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100f316c;
        fn_030e9b44(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100f317c;
    }
    fn_030e9d18(self, (char*)self + 36, &key);
}

extern "C" bool fn_025f913c(void*) { return false; }

extern "C" bool fn_025f9144(void*) { return false; }

extern "C" bool fn_025f914c(void* p) { return true; }

extern "C" bool fn_025f9154(void* p) { return false; }

extern "C" bool fn_025f915c(void* p) { return false; }

extern "C" bool fn_025f9164(void*) { return true; }

extern "C" void fn_025f916c(void*) {}

extern "C" int fn_025f917c(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_025f9184(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_025f91a4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025f91ac(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048be6c, data_1048be70, data_100f30fc, Token,
                            data_10485ed8, data_10486e88, data_100f30ec, Token, data_10485ed0,
                            data_10486d38, data_100f30dc);

extern "C" bool fn_025f91b8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
