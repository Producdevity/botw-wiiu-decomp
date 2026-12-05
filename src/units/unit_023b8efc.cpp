#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char fn_023b889c(void* p) { return *((unsigned char*)p + 129); }

extern "C" int data_1009f17c;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_023b6480(void* storage, const void* arg);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_023b88a4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(160);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_023b6480(storage, a);
    *(const void**)((char*)storage + 12) = &data_1009f17c;
    *(int*)((char*)storage + 148) = 0;
    void* field = (char*)storage + 148;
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

extern "C" void fn_023b64ec(void* object, unsigned flags);

extern "C" void fn_023b8944(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_023b64ec, 0, 0>(object, release_flags);
}

extern "C" unsigned char data_1009f168[];

extern "C" unsigned char data_1009f15c[];

extern "C" void fn_023b655c(void* arg0);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_023b8a20(void* self) {
    SafeString key;
    if (true) {
        fn_023b655c(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1009f168;
        fn_030e9d18(self, (char*)self + 148, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1009f15c;
    }
    fn_030e9aa8(self, (char*)self + 152, &key);
}

extern "C" bool fn_023b8a9c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023b8aa8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023b8ab4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023b8ac0(void* p) { return false; }

extern "C" bool fn_023b8ac8(void* p) { return false; }

extern "C" bool fn_023b8ad0(void* p) { return true; }

extern "C" bool fn_023b8ad8(void* p) { return false; }

extern "C" bool fn_023b8ae0(void* p) { return false; }

extern "C" bool fn_023b8ae8(void* p) { return true; }

extern "C" void* fn_023b8af4(void*, void*) { return 0; }

extern "C" int fn_023b8afc(const void*) { return 0; }

extern "C" bool fn_023b8b04(void* p) { return true; }

extern "C" void* fn_023b8b0c(const void*) { return 0; }

extern "C" bool fn_023b8b14(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023b8b28(void*) {}

extern "C" void* fn_023b8b2c(const void*, unsigned int) { return 0; }

extern "C" bool fn_023b8b34(void*, const void*) { return true; }

extern "C" const float data_1009f178;

extern "C" float fn_023b8b3c(void* p) { return data_1009f178; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0236aa4c(void*, const void*);

extern "C" unsigned char data_1009f308[];

extern "C" void* fn_023b8cc8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(172);
        if (!storage)
            return storage;
    }
    fn_0236aa4c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1009f308;
    return storage;
}

extern "C" void fn_0236ac44(void* object, unsigned flags);

extern "C" void fn_023b8d2c(void* object, unsigned flags) {
    teardown::destroy<fn_0236ac44, 0, 0>(object, flags);
}

extern "C" bool fn_023b8f50(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023b8f5c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023b8f68(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023b8f74(void*) { return false; }

extern "C" bool fn_023b8f7c(void*) { return false; }

extern "C" bool fn_023b8f84(void* p) { return true; }

extern "C" bool fn_023b8f8c(void* p) { return false; }

extern "C" bool fn_023b8f94(void* p) { return false; }

extern "C" bool fn_023b8f9c(void*) { return true; }

extern "C" void fn_023b8fa4(void*) {}

extern "C" void* fn_023b8fa8(void*, void*) { return 0; }

extern "C" int fn_023b8fb0(const void*) { return 0; }

extern "C" bool fn_023b8fb8(void*, void*, void*) { return true; }

extern "C" void* fn_023b8fc0(const void*) { return 0; }

extern "C" bool fn_023b8fc8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023b8fdc(void*) {}

extern "C" void* fn_023b8fe0(const void*, unsigned int) { return 0; }

extern "C" bool fn_023b8fe8(void*, const void*) { return true; }

extern "C" unsigned fn_023b8ff0(void* p) { return *(unsigned*)(*(char**)((char*)p + 24) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a674, data_1048a678, data_1009f2dc, Pointer,
                            data_10487104, data_10487108, data_1009f2cc, Pointer, data_10485ed4,
                            data_10486d3c, data_1009f2ac, Pointer, data_10485ed0, data_10486d38,
                            data_1009f29c);

extern "C" bool fn_023b8ffc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
