#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_032c14fc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_102a73f8[];

extern "C" void* fn_032c1550(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_102a73f8;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned char*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" bool fn_032c15c0(void* p) { return true; }

extern "C" unsigned char data_102a73b8[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_032c1900(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_102a73b8;
    }
    fn_030e9d18(self, (char*)self + 32, &key);
}

extern "C" unsigned data_1054d218;

extern "C" float data_1054d21c;

extern "C" float data_1054d220;

extern "C" unsigned data_1054d224;

extern "C" const float data_102a73f0;

extern "C" const float data_102a73f4;

extern "C" void fn_032c1d6c() {
    data_1054d218 = 0;
    data_1054d21c = data_102a73f0;
    data_1054d220 = data_102a73f4;
    data_1054d224 = 0x8004efu;
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c5dc, data_1048c5e0, data_102a7394, Token,
                            data_10485ed8, data_10486e88, data_102a7384, Token, data_10485ed0,
                            data_10486d38, data_102a7374);

extern "C" bool fn_032c1dac(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
