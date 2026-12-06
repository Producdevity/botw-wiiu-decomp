#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/safe_string.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02344874(void*, const void*);

extern "C" unsigned char data_1008a514[];

extern "C" void* fn_02343a40(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    fn_02344874(storage, arg);
    *(const void**)((char*)storage + 12) = data_1008a514;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02343aa4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_02343b00(void*, void*) { return true; }

extern "C" bool fn_02343b18(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02343b24(void*) { return false; }

extern "C" bool fn_02343b2c(void*) { return false; }

extern "C" bool fn_02343b34(void* p) { return true; }

extern "C" bool fn_02343b3c(void* p) { return false; }

extern "C" bool fn_02343b44(void* p) { return false; }

extern "C" bool fn_02343b4c(void*) { return true; }

extern "C" void fn_02343b54(void*) {}

extern "C" void* fn_02343b58(void*, void*) { return 0; }

extern "C" int fn_02343b60(const void*) { return 0; }

extern "C" bool fn_02343b68(void*, void*, void*) { return true; }

extern "C" void* fn_02343b70(const void*) { return 0; }

extern "C" bool fn_02343b78(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02343b8c(void*) {}

extern "C" void* fn_02343b90(const void*, unsigned int) { return 0; }

extern "C" bool fn_02343b98(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_02343bf0, Token, data_10489f7c, data_10489f80,
                            data_1008a504, Token, data_104877bc, data_104877c0, data_1008a4f4,
                            Pointer, data_1048739c, data_104873a0, data_1008a4e4, Token,
                            data_10487388, data_10487384, data_1008a4d4, Token, data_10487130,
                            data_10487158, data_1008a4c4, Pointer, data_10485ed4, data_10486d3c,
                            data_1008a4b4, Token, data_10485ed0, data_10486d38, data_1008a4a4);

extern "C" bool fn_02343bf0(const void*, const RuntimeTag* other) {
    return RuntimeType_02343bf0::isDerivedFrom(other);
}

extern "C" bool fn_02343db4(void* p) { return true; }

extern "C" int data_1008a680;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_022a0150(void* storage, const void* arg);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02343dbc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(52);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_022a0150(storage, a);
    *(const void**)((char*)storage + 12) = &data_1008a680;
    *(int*)((char*)storage + 40) = 0;
    void* field = (char*)storage + 40;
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

extern "C" void fn_022316e4(void* object, unsigned flags);

extern "C" void fn_02343e5c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_022316e4, 0, 0>(object, release_flags);
}

extern "C" void fn_022a01fc(void*);

extern "C" void fn_030ea2cc(void*);

extern "C" int fn_03794838(void*, void*, void*);

extern "C" void fn_02343f20(void* object) {
    fn_022a01fc(object);
    if (fn_03794838(object, 0, 0) != 0) {
        fn_030ea2cc(object);
    }
}

extern "C" unsigned char data_1008a670[];

extern "C" unsigned char data_1008a668[];

extern "C" void fn_022a02ac(void*);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_02343f70(void* self) {
    SafeString key;
    if (true) {
        fn_022a02ac(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1008a670;
        fn_030e9d18(self, (char*)self + 40, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1008a668;
    }
    fn_030e9aa8(self, (char*)self + 44, &key);
}

extern "C" bool fn_02343fec(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02343ff8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02344004(void* p) { return false; }

extern "C" bool fn_0234400c(void* p) { return false; }

extern "C" bool fn_02344014(void* p) { return true; }

extern "C" bool fn_0234401c(void* p) { return false; }

extern "C" bool fn_02344024(void* p) { return false; }

extern "C" bool fn_0234402c(void* p) { return true; }

extern "C" void* fn_02344038(void*, void*) { return 0; }

extern "C" int fn_02344040(const void*) { return 0; }

extern "C" bool fn_02344048(void* p) { return true; }

extern "C" void* fn_02344050(const void*) { return 0; }

extern "C" bool fn_02344058(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0234406c(void*) {}

extern "C" void* fn_02344070(const void*, unsigned int) { return 0; }

extern "C" bool fn_02344078(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104895cc, data_104895c8, data_1008a654, Pointer,
                            data_10487928, data_10487924, data_1008a644, Pointer, data_10487920,
                            data_1048791c, data_1008a634, Token, data_10485ed4, data_10486d3c,
                            data_1008a624, Token, data_10485ed0, data_10486d38, data_1008a614);

extern "C" bool fn_02344080(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_023442a4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

typedef int s32;

extern "C" void fn_02344994(void*);

extern "C" bool fn_030e9d18(const void*, void*, const void*);

extern "C" s32 data_1008a800;

namespace {
struct SubobjectOwner {
    unsigned char unknown_0[0x24];
    unsigned char member_24[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_0234451c(void* object) {
    TypeRecord record;

    fn_02344994(object);
    record.base = &data_10263910;
    record.type = &data_1008a800;
    fn_030e9d18(object, static_cast<SubobjectOwner*>(object)->member_24, &record.type);
}

extern "C" bool fn_023445c4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023445d0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023445dc(void* p) { return false; }

extern "C" bool fn_023445e4(void* p) { return false; }

extern "C" bool fn_023445ec(void* p) { return true; }

extern "C" bool fn_023445f4(void* p) { return true; }

extern "C" bool fn_023445fc(void* p) { return false; }

extern "C" bool fn_02344604(void* p) { return false; }

extern "C" bool fn_0234460c(void* p) { return true; }

extern "C" void* fn_02344618(void*, void*) { return 0; }

extern "C" int fn_02344620(const void*) { return 0; }

extern "C" bool fn_02344628(void* p) { return true; }

extern "C" void* fn_02344630(const void*) { return 0; }

extern "C" bool fn_02344638(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0234464c(void*) {}

extern "C" void* fn_02344650(const void*, unsigned int) { return 0; }

extern "C" bool fn_02344658(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(OnetimeMoveASPlayRuntimeType, Token, data_10489f84, data_10489f88,
                            data_1008a7e0, Token, data_104877bc, data_104877c0, data_1008a7d0,
                            Pointer, data_1048739c, data_104873a0, data_1008a7c0, Token,
                            data_10487388, data_10487384, data_1008a7b0, Token, data_10487130,
                            data_10487158, data_1008a7a0, Pointer, data_10485ed4, data_10486d3c,
                            data_1008a790, Token, data_10485ed0, data_10486d38, data_1008a780);

extern "C" bool fn_023446b0(const void*, const RuntimeTag* other) {
    return OnetimeMoveASPlayRuntimeType::isDerivedFrom(other);
}
