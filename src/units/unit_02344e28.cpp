#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/teardown.h"

extern "C" int data_1008a990;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_023455c0(void* storage, const void* arg);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02344874(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_023455c0(storage, a);
    *(const void**)((char*)storage + 12) = &data_1008a990;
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

extern "C" float data_1008a974;

extern "C" void fn_02345624(void*, void*);

extern "C" void fn_037946f0(void*, int, int, int, int, float);

namespace {
struct Handler {
    char unknown_0[28];
    int (*callback)(void*);
};

struct HandlerValueSource {
    char unknown_0[24];
    unsigned char* kind;
    int value_1c;
    Handler* handler;
};
} // namespace

extern "C" void fn_02344914(void* object, void* other) {
    static_cast<HandlerValueSource*>(object)->handler->callback(
        &static_cast<HandlerValueSource*>(object)->value_1c);
    fn_037946f0(object, static_cast<HandlerValueSource*>(object)->value_1c,
                *static_cast<HandlerValueSource*>(object)->kind, 0, 0, data_1008a974);
    fn_02345624(object, other);
}

extern "C" void fn_0234565c(void*);

extern "C" void fn_0234498c(int value) { fn_0234565c((void*)value); }

extern "C" void fn_023fec98(void* object);

extern "C" void fn_02344990(void* object) { fn_023fec98(object); }

extern "C" unsigned char data_1008a980[];

extern "C" unsigned char data_1008a978[];

extern "C" void fn_023fea2c(void*);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_02344994(void* self) {
    SafeString key;
    if (true) {
        fn_023fea2c(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1008a980;
        fn_030e9d18(self, (char*)self + 24, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1008a978;
    }
    fn_030e9aa8(self, (char*)self + 28, &key);
}

extern "C" bool fn_02344a10(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02344a1c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02344a28(void* p) { return false; }

extern "C" bool fn_02344a30(void* p) { return false; }

extern "C" bool fn_02344a38(void* p) { return true; }

extern "C" bool fn_02344a40(void* p) { return true; }

extern "C" bool fn_02344a48(void* p) { return false; }

extern "C" bool fn_02344a50(void* p) { return false; }

extern "C" bool fn_02344a58(void* p) { return true; }

extern "C" void* fn_02344a64(void*, void*) { return 0; }

extern "C" int fn_02344a6c(const void*) { return 0; }

extern "C" bool fn_02344a74(void* p) { return true; }

extern "C" void* fn_02344a7c(const void*) { return 0; }

extern "C" bool fn_02344a84(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02344a98(void*) {}

extern "C" void* fn_02344a9c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02344aa4(void*, const void*) { return true; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02344c7c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_023fe510(void*, const void*);

extern "C" unsigned char data_1008aaf8[];

extern "C" void* fn_02344cd0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    fn_023fe510(storage, arg);
    *(const void**)((char*)storage + 12) = data_1008aaf8;
    return storage;
}

extern "C" void fn_02344d34(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_02344d90(void*, void*) { return true; }

extern "C" unsigned data_104b9bdc;

extern "C" float data_104b9be0;

extern "C" float data_104b9be4;

extern "C" unsigned data_104b9be8;

extern "C" const float data_1008aaf0;

extern "C" const float data_1008aaf4;

extern "C" void fn_02344e28() {
    data_104b9bdc = 0;
    data_104b9be0 = data_1008aaf0;
    data_104b9be4 = data_1008aaf4;
    data_104b9be8 = 0x8004efu;
}

extern "C" bool fn_02344e68(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02344e74(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02344e80(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02344e8c(void*) { return false; }

extern "C" bool fn_02344e94(void*) { return false; }

extern "C" bool fn_02344e9c(void* p) { return true; }

extern "C" bool fn_02344ea4(void* p) { return false; }

extern "C" bool fn_02344eac(void* p) { return false; }

extern "C" bool fn_02344eb4(void*) { return true; }

extern "C" void fn_02344ebc(void*) {}

extern "C" void* fn_02344ec0(void*, void*) { return 0; }

extern "C" int fn_02344ec8(const void*) { return 0; }

extern "C" bool fn_02344ed0(void*, void*, void*) { return true; }

extern "C" void* fn_02344ed8(const void*) { return 0; }

extern "C" bool fn_02344ee0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02344ef4(void*) {}

extern "C" void* fn_02344ef8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02344f00(void*, const void*) { return true; }
