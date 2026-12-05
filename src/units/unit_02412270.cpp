#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/lookup_payload.h"

extern "C" int data_100ad610;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_024103a8(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02411568(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(168);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_024103a8(storage, a);
    *(const void**)((char*)storage + 12) = &data_100ad610;
    *(int*)((char*)storage + 156) = 0;
    void* field = (char*)storage + 156;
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

extern "C" void fn_024106e4(void*);

extern "C" void fn_030ea2cc(void*);

extern "C" int fn_03794838(void*, void*, void*);

extern "C" void fn_024116e0(void* object) {
    fn_024106e4(object);
    if (fn_03794838(object, 0, 0) != 0) {
        fn_030ea2cc(object);
    }
}

extern "C" unsigned char data_100ad600[];

extern "C" unsigned char data_100ad5f8[];

extern "C" void fn_02410df0(void*);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_02411730(void* self) {
    SafeString key;
    if (true) {
        fn_02410df0(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100ad600;
        fn_030e9d18(self, (char*)self + 156, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100ad5f8;
    }
    fn_030e9aa8(self, (char*)self + 160, &key);
}

extern "C" bool fn_024117ac(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024117b8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024117c4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_024117d0(void* p) { return false; }

extern "C" bool fn_024117d8(void* p) { return false; }

extern "C" bool fn_024117e0(void* p) { return true; }

extern "C" bool fn_024117e8(void* p) { return false; }

extern "C" bool fn_024117f0(void* p) { return false; }

extern "C" bool fn_024117f8(void* p) { return true; }

extern "C" void* fn_02411804(void*, void*) { return 0; }

extern "C" int fn_0241180c(const void*) { return 0; }

extern "C" bool fn_02411814(void* p) { return true; }

extern "C" void* fn_0241181c(const void*) { return 0; }

extern "C" bool fn_02411824(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02411838(void*) {}

extern "C" void* fn_0241183c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02411844(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048aabc, data_1048aac0, data_100ad5e4, Pointer,
                            data_10489f20, data_10489f1c, data_100ad5d4, Pointer, data_104875b8,
                            data_104875bc, data_100ad5c4, Token, data_10485ed4, data_10486d3c,
                            data_100ad5b4, Token, data_10485ed0, data_10486d38, data_100ad5a4);

extern "C" bool fn_0241184c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" bool fn_024122c4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02412308(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02412314(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02412320(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0241232c(void* p) { return false; }

extern "C" bool fn_02412334(void* p) { return false; }

extern "C" bool fn_0241233c(void* p) { return true; }

extern "C" bool fn_02412344(void* p) { return false; }

extern "C" bool fn_0241234c(void* p) { return false; }

extern "C" bool fn_02412354(void* p) { return true; }

extern "C" void* fn_02412360(void*, void*) { return 0; }

extern "C" int fn_02412368(const void*) { return 0; }

extern "C" bool fn_02412370(void* p) { return true; }

extern "C" void* fn_02412378(const void*) { return 0; }

extern "C" bool fn_02412380(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02412394(void*) {}

extern "C" void* fn_02412398(const void*, unsigned int) { return 0; }

extern "C" bool fn_02412530(void*, const void*) { return true; }
