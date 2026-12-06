#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

struct Vector3;

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" Vector3* fn_03793f2c(Vector3* storage);

extern "C" void fn_0379393c(void*);

extern "C" unsigned char data_100aad44[];

extern "C" const float data_100aaca8;

extern "C" void* fn_02403580(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(96);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100aad44;
    {
        char* m1 = (char*)storage + 16;
        if (!m1)
            m1 = (char*)fn_0308e578(16);
        if (m1) {
            *(unsigned*)(m1) = 0;
            *(unsigned*)(m1 + 4) = 0;
            *(unsigned*)(m1 + 8) = 0;
            *(unsigned*)(m1 + 12) = 0;
        }
    }
    {
        char* m2 = (char*)storage + 32;
        if (!m2)
            m2 = (char*)fn_0308e578(12);
        if (m2) {
            *(float*)(m2) = data_100aaca8;
            *(float*)(m2 + 4) = data_100aaca8;
            *(float*)(m2 + 8) = data_100aaca8;
        }
    }
    fn_03793f2c((Vector3*)((char*)storage + 44));
    fn_0379393c((char*)storage + 56);
    *(unsigned*)((char*)storage + 92) = 0;
    return storage;
}

extern "C" unsigned char data_100aace4[];

extern "C" unsigned char data_100aacec[];

extern "C" unsigned char data_100aad08[];

extern "C" unsigned char data_100aad24[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

struct Fn02403bc8Self {
    unsigned char unknown_0[16];
    void* params[4];
};

extern "C" void fn_02403bc8(Fn02403bc8Self* self) {
    SafeString key;
    const SafeString* k = &key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_100aace4;
    if (true) {
        fn_030e9b44(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100aacec;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100aad08;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100aad24;
    }
    fn_030e9be0(self, &self->params[3], k);
}

extern "C" bool fn_02403cd0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02403cdc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02403ce8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02403cf4(void* p) { return false; }

extern "C" bool fn_02403cfc(void* p) { return false; }

extern "C" bool fn_02403d04(void* p) { return true; }

extern "C" bool fn_02403d0c(void* p) { return true; }

extern "C" bool fn_02403d14(void* p) { return false; }

extern "C" bool fn_02403d1c(void* p) { return false; }

extern "C" bool fn_02403d24(void* p) { return true; }

extern "C" void* fn_02403d30(void*, void*) { return 0; }

extern "C" int fn_02403d38(const void*) { return 0; }

extern "C" bool fn_02403d40(void* p) { return true; }

extern "C" void* fn_02403d48(const void*) { return 0; }

extern "C" bool fn_02403d50(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02403d64(void*) {}

extern "C" void* fn_02403d68(const void*, unsigned int) { return 0; }

extern "C" bool fn_02403d70(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a9dc, data_1048a9d8, data_100aac98, Token,
                            data_10485ed4, data_10486d3c, data_100aac88, Token, data_10485ed0,
                            data_10486d38, data_100aac78);

extern "C" bool fn_02403d78(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
