#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" int fn_026ae714(void* p) { return 2; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1010ec40[];

extern "C" void* fn_026ae71c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_1010ec40;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026ae78c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_026ae7e0(void*, void*) { return true; }

extern "C" unsigned char data_1010ec08[];

extern "C" unsigned char data_1010ec1c[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_026aefd8(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1010ec08;
        fn_030e9be0(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1010ec1c;
    }
    fn_030e9be0(self, (char*)self + 36, &key);
}

extern "C" bool fn_026af380(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026af38c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026af398(void*) { return false; }

extern "C" bool fn_026af3a0(void*) { return false; }

extern "C" bool fn_026af3a8(void* p) { return true; }

extern "C" bool fn_026af3b0(void* p) { return false; }

extern "C" bool fn_026af3b8(void* p) { return false; }

extern "C" bool fn_026af3c0(void*) { return true; }

extern "C" void fn_026af3c8(void*) {}

extern "C" int fn_026af3d8(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_026af3e0(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_026af400(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026af408(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c584, data_1048c588, data_1010eb60, Token,
                            data_10485ed8, data_10486e88, data_1010eb50, Token, data_10485ed0,
                            data_10486d38, data_1010eb40);

extern "C" bool fn_026af48c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
