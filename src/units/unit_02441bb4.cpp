#include "botw/lookup_payload.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" int fn_02440eac(void* p) { return 16386; }

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_02440eb4(void* object, void* arg1, void* arg2) {
    fn_030e9aa8(*(const void**)object, arg1, arg2);
}

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_02440ebc(void* object, void* arg1, void* arg2) {
    fn_030e9b44(*(const void**)object, arg1, arg2);
}

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02440ec4(void* object, void* arg1, void* arg2) {
    fn_030e9be0(*(const void**)object, arg1, arg2);
}

extern "C" void fn_030e9c7c(void*, void*, void*);

extern "C" void fn_02440ecc(void* object, void* arg1, void* arg2) {
    fn_030e9c7c(*(void**)object, arg1, arg2);
}

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_02440ed4(void* object, void* arg1, void* arg2) {
    fn_030e9d18(*(const void**)object, arg1, arg2);
}

extern "C" bool fn_024412cc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02441310(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<10>(owner, output, key);
}

extern "C" bool fn_02441354(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02441ec8(void*, const void*);

extern "C" unsigned char data_100b6054[];

extern "C" void* fn_02441848(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(80);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02441ec8(storage, a);
    *(const void**)((char*)storage + 8) = data_100b6054;
    *(unsigned*)((char*)storage + 76) = 0;
    return storage;
}

extern "C" bool fn_02440edc(const void*, void*, const void*);

extern "C" unsigned char data_100b6038[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02441a74(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100b6038;
    }
    fn_02440edc(self, (char*)self + 12, &key);
}

extern "C" bool fn_02441ddc(void* p) { return (*(unsigned char*)((char*)p + 4) >> 1) & 1; }

extern "C" int fn_02441de8(void* object) { return (*(unsigned char*)((char*)object + 4)) & 1; }

extern "C" bool fn_02441df4(void* p) { return true; }

extern "C" bool fn_02441dfc(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487770, data_10487774, data_100b5fe0, Token,
                            data_10487754, data_10487778, data_100b5fd0, Token, data_10486f5c,
                            data_104871b4, data_100b5f98);

extern "C" bool fn_02441e04(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
