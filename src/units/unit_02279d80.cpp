#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/safe_string.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02344874(void*, const void*);

extern "C" unsigned char data_1006a26c[];

extern "C" void* fn_0227912c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    fn_02344874(storage, arg);
    *(const void**)((char*)storage + 12) = data_1006a26c;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02279190(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_022791ec(void*, void*) { return true; }

typedef int s32;

typedef float f32;

extern "C" void fn_02344914(void*, void*);

extern "C" void fn_037946f0(void*, int, int, int, int, float);

extern "C" f32 data_1006a25c;

extern "C" s32 data_1006a260;

extern "C" void fn_022791f4(void* object, void* context) {
    fn_02344914(object, context);
    fn_037946f0(object, (s32)&data_1006a260, 0, 0, 0, data_1006a25c);
}

extern "C" bool fn_02279250(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0227925c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02279268(void*) { return false; }

extern "C" bool fn_02279270(void*) { return false; }

extern "C" bool fn_02279278(void* p) { return true; }

extern "C" bool fn_02279280(void* p) { return false; }

extern "C" bool fn_02279288(void* p) { return false; }

extern "C" bool fn_02279290(void*) { return true; }

extern "C" void fn_02279298(void*) {}

extern "C" void* fn_0227929c(void*, void*) { return 0; }

extern "C" int fn_022792a4(const void*) { return 0; }

extern "C" bool fn_022792ac(void*, void*, void*) { return true; }

extern "C" void* fn_022792b4(const void*) { return 0; }

extern "C" bool fn_022792bc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022792d0(void*) {}

extern "C" void* fn_022792d4(const void*, unsigned int) { return 0; }

extern "C" bool fn_022792dc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_02279334, Token, data_10489374, data_10489378,
                            data_1006a24c, Token, data_104877bc, data_104877c0, data_1006a23c,
                            Pointer, data_1048739c, data_104873a0, data_1006a22c, Token,
                            data_10487388, data_10487384, data_1006a21c, Token, data_10487130,
                            data_10487158, data_1006a20c, Pointer, data_10485ed4, data_10486d3c,
                            data_1006a1fc, Token, data_10485ed0, data_10486d38, data_1006a1ec);

extern "C" bool fn_02279334(const void*, const RuntimeTag* other) {
    return RuntimeType_02279334::isDerivedFrom(other);
}

extern "C" void* fn_023fe8ec(void*, const void*);

extern "C" unsigned char data_1006a3c8[];

extern "C" void* fn_022794f8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    fn_023fe8ec(storage, arg);
    *(const void**)((char*)storage + 12) = data_1006a3c8;
    return storage;
}

typedef unsigned char u8;

extern "C" void fn_023fe95c(unsigned char*);

extern "C" f32 data_1006a3bc;

extern "C" s32 data_1006a3c0;

extern "C" void fn_0227955c(u8* object) {
    fn_023fe95c(object);
    fn_037946f0(object, (s32)&data_1006a3c0, 0, 0, 0, data_1006a3bc);
}

extern "C" bool fn_022795ac(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022795b8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022795c4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022795d0(void*) { return false; }

extern "C" bool fn_022795d8(void*) { return false; }

extern "C" bool fn_022795e0(void* p) { return true; }

extern "C" bool fn_022795e8(void*, void*) { return true; }

extern "C" bool fn_022795f0(void* p) { return false; }

extern "C" bool fn_022795f8(void* p) { return false; }

extern "C" bool fn_02279600(void*) { return true; }

extern "C" void fn_02279608(void*) {}

extern "C" void* fn_0227960c(void*, void*) { return 0; }

extern "C" int fn_02279614(const void*) { return 0; }

extern "C" bool fn_0227961c(void*, void*, void*) { return true; }

extern "C" void* fn_02279624(const void*) { return 0; }

extern "C" bool fn_0227962c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02279640(void*) {}

extern "C" void* fn_02279644(const void*, unsigned int) { return 0; }

extern "C" bool fn_0227964c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048937c, data_10489380, data_1006a3ac, Pointer,
                            data_10487388, data_10487384, data_1006a39c, Pointer, data_10487130,
                            data_10487158, data_1006a38c, Token, data_10485ed4, data_10486d3c,
                            data_1006a37c, Token, data_10485ed0, data_10486d38, data_1006a36c);

extern "C" bool fn_02279654(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_02279794(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void* fn_02437f54(void*, const void*);

extern "C" unsigned char data_1006a534[];

extern "C" void* fn_022797e8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(96);
        if (!storage)
            return storage;
    }
    fn_02437f54(storage, arg);
    *(const void**)((char*)storage + 12) = data_1006a534;
    return storage;
}

extern "C" void fn_02438238(void*);

extern "C" f32 data_1006a518;

extern "C" s32 data_1006a51c;

extern "C" void fn_0227984c(void* object) {
    fn_02438238(object);
    fn_037946f0(object, (s32)&data_1006a51c, 1, 0, 0, data_1006a518);
}

extern "C" bool fn_0227989c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022798a8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022798b4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022798c0(void*) { return false; }

extern "C" bool fn_022798c8(void*) { return false; }

extern "C" bool fn_022798d0(void* p) { return true; }

extern "C" bool fn_022798d8(void*, void*) { return true; }

extern "C" bool fn_022798e0(void* p) { return false; }

extern "C" bool fn_022798e8(void* p) { return false; }

extern "C" bool fn_022798f0(void*) { return true; }

extern "C" void fn_022798f8(void*) {}

extern "C" void* fn_022798fc(void*, void*) { return 0; }

extern "C" int fn_02279904(const void*) { return 0; }

extern "C" bool fn_0227990c(void*, void*, void*) { return true; }

extern "C" void* fn_02279914(const void*) { return 0; }

extern "C" bool fn_0227991c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02279930(void*) {}

extern "C" void* fn_02279934(const void*, unsigned int) { return 0; }

extern "C" bool fn_0227993c(void*, const void*) { return true; }

extern "C" bool fn_022799a8(void* p) { return true; }

extern "C" void fn_02279af0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" int data_1006a738;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0226abcc(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02279b4c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(120);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0226abcc(storage, a);
    *(const void**)((char*)storage + 12) = &data_1006a738;
    *(int*)((char*)storage + 108) = 0;
    void* field = (char*)storage + 108;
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

extern "C" void fn_02279bec(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" unsigned char data_1006a71c[];

extern "C" unsigned char data_1006a724[];

extern "C" void fn_0226b3cc(void* arg0);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_02279c48(void* self) {
    SafeString key;
    if (true) {
        fn_0226b3cc(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1006a71c;
        fn_030e9b44(self, (char*)self + 108, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1006a724;
    }
    fn_030e9aa8(self, (char*)self + 112, &key);
}

extern "C" unsigned data_104b2360;

extern "C" float data_104b2364;

extern "C" float data_104b2368;

extern "C" unsigned data_104b236c;

extern "C" const float data_1006a730;

extern "C" const float data_1006a734;

extern "C" void fn_02279d80() {
    data_104b2360 = 0;
    data_104b2364 = data_1006a730;
    data_104b2368 = data_1006a734;
    data_104b236c = 0x8004efu;
}

extern "C" bool fn_02279dc0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02279dcc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02279dd8(void* p) { return false; }

extern "C" bool fn_02279de0(void* p) { return false; }

extern "C" bool fn_02279de8(void* p) { return true; }

extern "C" bool fn_02279df0(void* p) { return true; }

extern "C" bool fn_02279dfc(void* p) { return false; }

extern "C" bool fn_02279e04(void* p) { return false; }

extern "C" bool fn_02279e0c(void* p) { return true; }

extern "C" void* fn_02279e18(void*, void*) { return 0; }

extern "C" int fn_02279e20(const void*) { return 0; }

extern "C" bool fn_02279e28(void* p) { return true; }

extern "C" void* fn_02279e30(const void*) { return 0; }

extern "C" bool fn_02279e38(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02279e4c(void*) {}

extern "C" void* fn_02279e50(const void*, unsigned int) { return 0; }

extern "C" bool fn_02279e58(void*, const void*) { return true; }

extern "C" bool fn_02279e64(void* p) { return true; }
