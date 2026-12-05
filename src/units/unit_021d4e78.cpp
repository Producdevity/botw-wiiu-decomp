#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_10046f18;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0245c95c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_021d47f8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(64);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0245c95c(storage, a);
    *(const void**)((char*)storage + 12) = &data_10046f18;
    *(int*)((char*)storage + 52) = 0;
    void* field = (char*)storage + 52;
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

extern "C" unsigned char data_10046ef8[];

extern "C" unsigned char data_10046eec[];

struct WaterFloatBase;

extern "C" void fn_0245cc9c(WaterFloatBase*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_021d4dfc(void* self) {
    SafeString key;
    if (true) {
        fn_0245cc9c((WaterFloatBase*)self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10046ef8;
        fn_030e9be0(self, (char*)self + 52, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10046eec;
    }
    fn_030e9aa8(self, (char*)self + 56, &key);
}

extern "C" bool fn_021d4ecc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021d4ed8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021d4ee4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021d4ef0(void* p) { return false; }

extern "C" bool fn_021d4ef8(void* p) { return false; }

extern "C" bool fn_021d4f00(void* p) { return true; }

extern "C" bool fn_021d4f08(void* p) { return false; }

extern "C" bool fn_021d4f10(void* p) { return false; }

extern "C" bool fn_021d4f18(void* p) { return true; }

extern "C" void* fn_021d4f24(void*, void*) { return 0; }

extern "C" int fn_021d4f2c(const void*) { return 0; }

extern "C" bool fn_021d4f34(void* p) { return true; }

extern "C" void* fn_021d4f3c(const void*) { return 0; }

extern "C" bool fn_021d4f44(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021d4f58(void*) {}

extern "C" void* fn_021d4f5c(const void*, unsigned int) { return 0; }

extern "C" bool fn_021d4f64(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048865c, data_10488660, data_10046ec8, Pointer,
                            data_104875b8, data_104875bc, data_10046eb8, Pointer, data_10485ed4,
                            data_10486d3c, data_10046ea8, Pointer, data_10485ed0, data_10486d38,
                            data_10046e98);

extern "C" bool fn_021d4f6c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
