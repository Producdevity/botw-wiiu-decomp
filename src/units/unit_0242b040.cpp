#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/safe_string.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_024284ec(void*, const void*);

extern "C" unsigned char data_100b24b8[];

extern "C" void* fn_0242a1f4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(68);
        if (!storage)
            return storage;
    }
    fn_024284ec(storage, arg);
    *(const void**)((char*)storage + 12) = data_100b24b8;
    return storage;
}

extern "C" void fn_0242859c(void* object, unsigned flags);

extern "C" void fn_0242a258(void* object, unsigned flags) {
    teardown::destroy<fn_0242859c, 0, 0>(object, flags);
}

extern "C" bool fn_0242a2cc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0242a2d8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0242a2e4(void*) { return false; }

extern "C" bool fn_0242a2ec(void*) { return false; }

extern "C" bool fn_0242a2f4(void* p) { return true; }

extern "C" bool fn_0242a2fc(void*, void*) { return true; }

extern "C" bool fn_0242a304(void* p) { return false; }

extern "C" bool fn_0242a30c(void* p) { return false; }

extern "C" bool fn_0242a314(void*) { return true; }

extern "C" void fn_0242a31c(void*) {}

extern "C" void* fn_0242a320(void*, void*) { return 0; }

extern "C" int fn_0242a328(const void*) { return 0; }

extern "C" bool fn_0242a330(void*, void*, void*) { return true; }

extern "C" void* fn_0242a338(const void*) { return 0; }

extern "C" bool fn_0242a340(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0242a354(void*) {}

extern "C" void* fn_0242a358(const void*, unsigned int) { return 0; }

extern "C" bool fn_0242a360(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_0242a3b8, Token, data_1048ac8c, data_1048ac90,
                            data_100b2498, Token, data_1048ac78, data_1048ac74, data_100b2488,
                            Pointer, data_1048739c, data_104873a0, data_100b2478, Token,
                            data_10487388, data_10487384, data_100b2468, Token, data_10487130,
                            data_10487158, data_100b2458, Pointer, data_10485ed4, data_10486d3c,
                            data_100b2448, Token, data_10485ed0, data_10486d38, data_100b2438);

extern "C" bool fn_0242a3b8(const void*, const RuntimeTag* other) {
    return RuntimeType_0242a3b8::isDerivedFrom(other);
}

extern "C" int data_100b2634;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0244682c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0242a57c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(52);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0244682c(storage, a);
    *(const void**)((char*)storage + 12) = &data_100b2634;
    void* member = (char*)storage + 44;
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

extern "C" int fn_0242a610() { return 1; }

extern "C" void fn_023fec98(void* object);

extern "C" void fn_0242a694(void* object) { fn_023fec98(object); }

typedef int s32;

extern "C" void fn_024468d0(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_100b262c;

namespace {
struct SubobjectOwner {
    char unknown_0[0x2C];
    char member;
};
} // namespace

extern "C" void fn_0242a698(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_024468d0(object);
    registration.second = &data_10263910;
    registration.first = &data_100b262c;
    fn_030e9aa8(object, &static_cast<SubobjectOwner*>(object)->member, &registration.first);
}

extern "C" bool fn_0242a6ec(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0242a6f8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0242a704(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0242a710(void* p) { return false; }

extern "C" bool fn_0242a718(void* p) { return false; }

extern "C" bool fn_0242a720(void* p) { return true; }

extern "C" bool fn_0242a728(void* p) { return false; }

extern "C" bool fn_0242a730(void* p) { return false; }

extern "C" bool fn_0242a738(void* p) { return true; }

extern "C" void* fn_0242a744(void*, void*) { return 0; }

extern "C" int fn_0242a74c(const void*) { return 0; }

extern "C" bool fn_0242a754(void* p) { return true; }

extern "C" void* fn_0242a75c(const void*) { return 0; }

extern "C" bool fn_0242a764(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0242a778(void*) {}

extern "C" void* fn_0242a77c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0242a784(void*, const void*) { return true; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0242a90c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void fn_0229cb74(void* object, unsigned flags);

extern "C" void fn_0242a9dc(void* object, unsigned flags) {
    teardown::destroy<fn_0229cb74, 0, 0>(object, flags);
}

extern "C" unsigned char data_100b279c[];

extern "C" unsigned char data_100b27a4[];

extern "C" void fn_0229ccac(void*);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_0242ab18(void* self) {
    SafeString key;
    if (true) {
        fn_0229ccac(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100b279c;
        fn_030e9b44(self, (char*)self + 40, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100b27a4;
    }
    fn_030e9b44(self, (char*)self + 44, &key);
}

extern "C" bool fn_0242ab94(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0242aba0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0242abac(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0242abb8(void*) { return false; }

extern "C" bool fn_0242abc0(void*) { return false; }

extern "C" bool fn_0242abc8(void* p) { return true; }

extern "C" bool fn_0242abd0(void* p) { return false; }

extern "C" bool fn_0242abd8(void* p) { return false; }

extern "C" bool fn_0242abe0(void*) { return true; }

extern "C" void fn_0242abe8(void*) {}

extern "C" void* fn_0242abec(void*, void*) { return 0; }

extern "C" int fn_0242abf4(const void*) { return 0; }

extern "C" bool fn_0242abfc(void*, void*, void*) { return true; }

extern "C" void* fn_0242ac04(const void*) { return 0; }

extern "C" bool fn_0242ac0c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0242ac20(void*) {}

extern "C" void* fn_0242ac24(const void*, unsigned int) { return 0; }

extern "C" bool fn_0242ac2c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ac94, data_1048ac98, data_100b2778, Pointer,
                            data_10489560, data_10489564, data_100b2768, Pointer, data_104894e0,
                            data_104894e4, data_100b2758, Token, data_10485ed4, data_10486d3c,
                            data_100b2748, Token, data_10485ed0, data_10486d38, data_100b2738);

extern "C" bool fn_0242ac34(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_0242ae34(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" unsigned char data_100b293c[];

extern "C" unsigned char data_100b2954[];

extern "C" unsigned char data_100b2944[];

extern "C" void fn_02309b98(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" void fn_0242afa4(void* self) {
    SafeString key;
    if (true) {
        if (true) {
            fn_02309b98(self);
            key.vtable = &data_10263910;
            key.string = (const char*)data_100b293c;
            fn_030e9b44(self, (char*)self + 60, &key);
            key.vtable = &data_10263910;
            key.string = (const char*)data_100b2954;
        }
        fn_030e9be0(self, (char*)self + 64, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100b293c;
        key.string = (const char*)data_100b2944;
    }
    fn_030e9be0(self, (char*)self + 68, &key);
}

extern "C" unsigned data_104c6858;

extern "C" float data_104c685c;

extern "C" float data_104c6860;

extern "C" unsigned data_104c6864;

extern "C" const float data_100b2964;

extern "C" const float data_100b2968;

extern "C" void fn_0242b040() {
    data_104c6858 = 0;
    data_104c685c = data_100b2964;
    data_104c6860 = data_100b2968;
    data_104c6864 = 0x8004efu;
}

extern "C" bool fn_0242b080(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0242b08c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0242b098(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0242b0a4(void* p) { return false; }

extern "C" bool fn_0242b0ac(void* p) { return false; }

extern "C" bool fn_0242b0b4(void* p) { return true; }

extern "C" bool fn_0242b0bc(void* p) { return false; }

extern "C" bool fn_0242b0c4(void* p) { return false; }

extern "C" bool fn_0242b0cc(void* p) { return true; }

extern "C" void* fn_0242b0d8(void*, void*) { return 0; }

extern "C" int fn_0242b0e0(const void*) { return 0; }

extern "C" bool fn_0242b0e8(void* p) { return true; }

extern "C" void* fn_0242b0f0(const void*) { return 0; }

extern "C" bool fn_0242b0f8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0242b10c(void*) {}

extern "C" void* fn_0242b110(const void*, unsigned int) { return 0; }

extern "C" bool fn_0242b118(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(TimeredNeckSpinRuntimeType, Token, data_1048ac9c, data_1048aca0,
                            data_100b2910, Token, data_10487964, data_10487968, data_100b2900,
                            Pointer, data_1048795c, data_10487960, data_100b28f0, Token,
                            data_10487388, data_10487384, data_100b28e0, Token, data_10487130,
                            data_10487158, data_100b28d0, Pointer, data_10485ed4, data_10486d3c,
                            data_100b28c0, Token, data_10485ed0, data_10486d38, data_100b28b0);

extern "C" bool fn_0242b120(const void*, const RuntimeTag* other) {
    return TimeredNeckSpinRuntimeType::isDerivedFrom(other);
}
