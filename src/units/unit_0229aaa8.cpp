#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02299e2c(void* p) { return false; }

extern "C" void* fn_02299e34(void* p) { return (char*)p + 16; }

extern "C" int data_1006e910;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_02296790(void* storage, const void* arg);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02299e3c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02296790(storage, a);
    *(const void**)((char*)storage + 12) = &data_1006e910;
    *(int*)((char*)storage + 24) = 0;
    void* field = (char*)storage + 24;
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

extern "C" void fn_02296800(void* object, unsigned flags);

extern "C" void fn_02299edc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02296800, 0, 0>(object, release_flags);
}

extern "C" void fn_02296ad8(void*);

extern "C" int fn_02296aa0(void*);

extern "C" void fn_030ea2cc(void*);

extern "C" void fn_02299f88(void* self) {
    fn_02296ad8(self);
    if (fn_02296aa0(self) != 0) {
        fn_030ea2cc(self);
    }
}

extern "C" unsigned char data_1006e900[];

extern "C" unsigned char data_1006e8f8[];

extern "C" void fn_02296ae0(void*);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_02299fd0(void* self) {
    SafeString key;
    if (true) {
        fn_02296ae0(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1006e900;
        fn_030e9d18(self, (char*)self + 24, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1006e8f8;
    }
    fn_030e9aa8(self, (char*)self + 28, &key);
}

extern "C" bool fn_0229a04c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0229a058(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0229a064(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0229a070(void* p) { return false; }

extern "C" bool fn_0229a078(void* p) { return false; }

extern "C" bool fn_0229a080(void* p) { return true; }

extern "C" bool fn_0229a088(void* p) { return false; }

extern "C" bool fn_0229a090(void* p) { return false; }

extern "C" bool fn_0229a098(void* p) { return true; }

extern "C" void* fn_0229a0a4(void*, void*) { return 0; }

extern "C" int fn_0229a0ac(const void*) { return 0; }

extern "C" bool fn_0229a0b4(void* p) { return true; }

extern "C" void* fn_0229a0bc(const void*) { return 0; }

extern "C" bool fn_0229a0c4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0229a0d8(void*) {}

extern "C" void* fn_0229a0dc(const void*, unsigned int) { return 0; }

extern "C" bool fn_0229a0e4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489558, data_1048955c, data_1006e8e8, Pointer,
                            data_104894e0, data_104894e4, data_1006e8d8, Pointer, data_10485ed4,
                            data_10486d3c, data_1006e8c8, Pointer, data_10485ed0, data_10486d38,
                            data_1006e8b8);

extern "C" bool fn_0229a0ec(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_022988bc(void*, const void*);

extern "C" unsigned char data_1006ea60[];

extern "C" void* fn_0229a1e8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    fn_022988bc(storage, arg);
    *(const void**)((char*)storage + 12) = data_1006ea60;
    return storage;
}

extern "C" void fn_0229897c(void* object, unsigned flags);

extern "C" void fn_0229a24c(void* object, unsigned flags) {
    teardown::destroy<fn_0229897c, 0, 0>(object, flags);
}

extern "C" void fn_02298a48(void*);

extern "C" void fn_030ea2cc(void*);

extern "C" void fn_0229a2dc(void* object) {
    fn_02298a48(object);
    if (fn_02296aa0(object) != 0) {
        fn_030ea2cc(object);
    }
}

extern "C" bool fn_0229a328(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0229a334(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0229a340(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0229a34c(void* p) { return false; }

extern "C" bool fn_0229a354(void* p) { return false; }

extern "C" bool fn_0229a35c(void* p) { return true; }

extern "C" bool fn_0229a364(void* p) { return false; }

extern "C" bool fn_0229a36c(void* p) { return false; }

extern "C" bool fn_0229a374(void* p) { return true; }

extern "C" void* fn_0229a380(void*, void*) { return 0; }

extern "C" int fn_0229a388(const void*) { return 0; }

extern "C" bool fn_0229a390(void* p) { return true; }

extern "C" void* fn_0229a398(const void*) { return 0; }

extern "C" bool fn_0229a3a0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0229a3b4(void*) {}

extern "C" void* fn_0229a3b8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0229a3c0(void*, const void*) { return true; }

extern "C" void* fn_0229cab4(void*, const void*);

extern "C" unsigned char data_1006ebb0[];

extern "C" void* fn_0229a508(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    fn_0229cab4(storage, arg);
    *(const void**)((char*)storage + 12) = data_1006ebb0;
    return storage;
}

extern "C" void fn_0229cb74(void* object, unsigned flags);

extern "C" void fn_0229a56c(void* object, unsigned flags) {
    teardown::destroy<fn_0229cb74, 0, 0>(object, flags);
}

extern "C" void fn_0229cc40(void*);

extern "C" void fn_0229a5fc(void* object) {
    fn_0229cc40(object);
    if (fn_02296aa0(object) != 0) {
        fn_030ea2cc(object);
    }
}

extern "C" bool fn_0229a648(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0229a654(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0229a660(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0229a66c(void*) { return false; }

extern "C" bool fn_0229a674(void*) { return false; }

extern "C" bool fn_0229a67c(void* p) { return true; }

extern "C" bool fn_0229a684(void* p) { return false; }

extern "C" bool fn_0229a68c(void* p) { return false; }

extern "C" bool fn_0229a694(void*) { return true; }

extern "C" void fn_0229a69c(void*) {}

extern "C" void* fn_0229a6a0(void*, void*) { return 0; }

extern "C" int fn_0229a6a8(const void*) { return 0; }

extern "C" bool fn_0229a6b0(void*, void*, void*) { return true; }

extern "C" void* fn_0229a6b8(const void*) { return 0; }

extern "C" bool fn_0229a6c0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0229a6d4(void*) {}

extern "C" void* fn_0229a6d8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0229a6e0(void*, const void*) { return true; }

extern "C" void fn_0229a928(void* object, unsigned flags) {
    teardown::destroy<fn_02296800, 0, 0>(object, flags);
}

extern "C" bool fn_0229aafc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0229ab08(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0229ab14(void* p) { return false; }

extern "C" bool fn_0229ab1c(void* p) { return false; }

extern "C" bool fn_0229ab24(void* p) { return true; }

extern "C" bool fn_0229ab2c(void* p) { return false; }

extern "C" bool fn_0229ab34(void* p) { return false; }

extern "C" bool fn_0229ab3c(void* p) { return true; }

extern "C" void* fn_0229ab48(void*, void*) { return 0; }

extern "C" int fn_0229ab50(const void*) { return 0; }

extern "C" bool fn_0229ab58(void* p) { return true; }

extern "C" void* fn_0229ab60(const void*) { return 0; }

extern "C" bool fn_0229ab68(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0229ab7c(void*) {}

extern "C" void* fn_0229ab80(const void*, unsigned int) { return 0; }

extern "C" bool fn_0229ab88(void*, const void*) { return true; }
