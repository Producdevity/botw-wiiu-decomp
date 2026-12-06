#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10160eec[];

extern "C" void* fn_029079bc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_10160eec;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02907a2c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02907a80(void*, void*) { return true; }

extern "C" void fn_02907fb0(void*) {}

extern "C" unsigned char data_10160eb8[];

extern "C" unsigned char data_10160ecc[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_030ea1f4(void*, void*, void*);

extern "C" void fn_02907fb4(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10160eb8;
        fn_030e9d18(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10160ecc;
    }
    fn_030ea1f4(self, (char*)self + 36, &key);
}

extern "C" bool fn_02908174(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02908180(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0290818c(void*) { return false; }

extern "C" bool fn_02908194(void*) { return false; }

extern "C" bool fn_0290819c(void* p) { return true; }

extern "C" bool fn_029081a4(void* p) { return false; }

extern "C" bool fn_029081ac(void* p) { return false; }

extern "C" bool fn_029081b4(void*) { return true; }

extern "C" void fn_029081bc(void*) {}

extern "C" int fn_029081cc(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_029081d4(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_029081f4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_029081fc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048dd20, data_1048dd1c, data_10160e2c, Token,
                            data_10485ed8, data_10486e88, data_10160e1c, Token, data_10485ed0,
                            data_10486d38, data_10160e0c);

extern "C" bool fn_02908208(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
