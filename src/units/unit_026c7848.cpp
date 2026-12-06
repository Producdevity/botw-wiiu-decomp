#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10111ea4[];

extern "C" void* fn_026c728c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_10111ea4;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026c72fc(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_026c7350(void*, void*) { return true; }

extern "C" void fn_026c77d0(void*) {}

extern "C" unsigned char data_10111e88[];

extern "C" unsigned char data_10111e90[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_026c77d4(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10111e88;
        fn_030e9be0(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10111e90;
    }
    fn_030e9be0(self, (char*)self + 36, &key);
}

extern "C" bool fn_026c789c(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_026c7a10(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026c7a1c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026c7a28(void*) { return false; }

extern "C" bool fn_026c7a30(void*) { return false; }

extern "C" bool fn_026c7a38(void* p) { return true; }

extern "C" bool fn_026c7a40(void* p) { return false; }

extern "C" bool fn_026c7a48(void* p) { return false; }

extern "C" bool fn_026c7a50(void*) { return true; }

extern "C" void fn_026c7a58(void*) {}

extern "C" int fn_026c7bb4(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_026c7bbc(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_026c7bdc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026c7be4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c644, data_1048c648, data_10111e3c, Token,
                            data_10485ed8, data_10486e88, data_10111e2c, Token, data_10485ed0,
                            data_10486d38, data_10111e1c);

extern "C" bool fn_026c7bf0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
