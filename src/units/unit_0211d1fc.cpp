#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/ranged_handle.h"
#include "botw/safe_string.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_020f2964(void*, const void*);

extern "C" unsigned char data_1002695c[];

extern "C" void* fn_0211c91c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(108);
        if (!storage)
            return storage;
    }
    fn_020f2964(storage, arg);
    *(const void**)((char*)storage + 12) = data_1002695c;
    return storage;
}

extern "C" bool fn_0211ca28(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0211ca34(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0211ca40(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0211ca4c(void*) { return false; }

extern "C" bool fn_0211ca54(void*) { return false; }

extern "C" bool fn_0211ca5c(void* p) { return true; }

extern "C" bool fn_0211ca64(void* p) { return false; }

extern "C" bool fn_0211ca6c(void* p) { return false; }

extern "C" bool fn_0211ca74(void*) { return true; }

extern "C" void fn_0211ca7c(void*) {}

extern "C" void* fn_0211ca80(void*, void*) { return 0; }

extern "C" int fn_0211ca88(const void*) { return 0; }

extern "C" bool fn_0211ca90(void*, void*, void*) { return true; }

extern "C" void* fn_0211ca98(const void*) { return 0; }

extern "C" bool fn_0211caa0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0211cab4(void*) {}

extern "C" void* fn_0211cab8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0211cac0(void*, const void*) { return true; }

extern "C" void* fn_0211cad4(void* p) { return (char*)p + 32; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_0211cadc, Token, data_10487a50, data_10487a54,
                            data_1002694c, Token, data_1048774c, data_10487750, data_1002693c,
                            Pointer, data_10487744, data_10487748, data_10026904, Token,
                            data_10487388, data_10487384, data_100268f4, Token, data_10487130,
                            data_10487158, data_100268e4, Pointer, data_10485ed4, data_10486d3c,
                            data_100268d4, Token, data_10485ed0, data_10486d38, data_100268c4);

extern "C" bool fn_0211cadc(const void*, const RuntimeTag* other) {
    return RuntimeType_0211cadc::isDerivedFrom(other);
}

extern "C" int fn_0211cca0(void* p) { return 4; }

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void* object, unsigned flags);

struct Opaque_0211cdd4_20 {
    RangedHandle handle_0;

    void release() { handle_0.release(); }
};

struct Opaque_0211cdd4 {
    unsigned char unknown_0[4];
    unsigned char base_4[4];
    unsigned char unknown_8[12];
    unsigned char handle_14[4];
    unsigned char unknown_18[8];
    Opaque_0211cdd4_20 member_20;
};

extern "C" void fn_0211cdd4(Opaque_0211cdd4* self, unsigned flags) {
    if (self) {
        if (&self->member_20) {
            self->member_20.release();
        }
        fn_0378da14(self->handle_14);
        fn_030eb73c(self->base_4, 2);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" bool fn_0211ce64(void* p) { return true; }

extern "C" unsigned char data_10026b04[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ea0cc(void*, void*, void*);

extern "C" void fn_0211d0ec(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10026b04;
    }
    fn_030ea0cc(self, (char*)self + 16, &key);
}

extern "C" unsigned data_1049fd24;

extern "C" float data_1049fd28;

extern "C" float data_1049fd2c;

extern "C" unsigned data_1049fd30;

extern "C" const float data_10026b14;

extern "C" const float data_10026b18;

extern "C" void fn_0211d1fc() {
    data_1049fd24 = 0;
    data_1049fd28 = data_10026b14;
    data_1049fd2c = data_10026b18;
    data_1049fd30 = 0x8004efu;
}

extern "C" bool fn_0211d23c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0211d248(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0211d254(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0211d260(void* p) { return false; }

extern "C" bool fn_0211d268(void* p) { return false; }

extern "C" bool fn_0211d270(void* p) { return true; }

extern "C" bool fn_0211d278(void* p) { return false; }

extern "C" bool fn_0211d280(void* p) { return true; }

extern "C" void* fn_0211d28c(void*, void*) { return 0; }

extern "C" int fn_0211d294(const void*) { return 0; }

extern "C" bool fn_0211d29c(void* p) { return true; }

extern "C" void* fn_0211d2a4(const void*) { return 0; }

extern "C" bool fn_0211d2ac(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0211d2c0(void*) {}

extern "C" void* fn_0211d2c4(const void*, unsigned int) { return 0; }

extern "C" bool fn_0211d2cc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487a58, data_10487a5c, data_10026acc, Token,
                            data_10485ed4, data_10486d3c, data_10026a8c, Token, data_10485ed0,
                            data_10486d38, data_10026a7c);

extern "C" bool fn_0211d2d8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
