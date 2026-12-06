#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_022f88cc(void*, const void*);

extern "C" unsigned char data_100b8688[];

extern "C" void* fn_0244bc5c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(144);
        if (!storage)
            return storage;
    }
    fn_022f88cc(storage, arg);
    *(const void**)((char*)storage + 12) = data_100b8688;
    return storage;
}

typedef int s32;

typedef float f32;

extern "C" void fn_022f89fc(void*, void*);

extern "C" void fn_037946f0(void*, int, int, int, int, float);

extern "C" f32 data_100b8678;

extern "C" s32 data_100b867c;

extern "C" void fn_0244bcc0(void* object, void* value) {
    fn_022f89fc(object, value);
    fn_037946f0(object, (s32)&data_100b867c, 1, 0, 0, data_100b8678);
}

extern "C" bool fn_0244bd10(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0244bd1c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0244bd28(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0244bd34(void*) { return false; }

extern "C" bool fn_0244bd3c(void*) { return false; }

extern "C" bool fn_0244bd44(void* p) { return true; }

extern "C" bool fn_0244bd4c(void*, void*) { return true; }

extern "C" bool fn_0244bd54(void* p) { return false; }

extern "C" bool fn_0244bd5c(void* p) { return false; }

extern "C" bool fn_0244bd64(void*) { return true; }

extern "C" void fn_0244bd6c(void*) {}

extern "C" void* fn_0244bd70(void*, void*) { return 0; }

extern "C" int fn_0244bd78(const void*) { return 0; }

extern "C" bool fn_0244bd80(void*, void*, void*) { return true; }

extern "C" void* fn_0244bd88(const void*) { return 0; }

extern "C" bool fn_0244bd90(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0244bda4(void*) {}

extern "C" void* fn_0244bda8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0244bdb0(void*, const void*) { return true; }

extern "C" const float data_100b8684;

extern "C" float fn_0244bdb8(void* p) { return data_100b8684; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ae74, data_1048ae78, data_100b8668, Pointer,
                            data_10487160, data_1048715c, data_100b8658, Pointer, data_10487130,
                            data_10487158, data_100b8648, Token, data_10485ed4, data_10486d3c,
                            data_100b8638, Token, data_10485ed0, data_10486d38, data_100b8628);

extern "C" bool fn_0244bdc4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0244bf04(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void* fn_023fe510(void*, const void*);

extern "C" unsigned char data_100b8810[];

extern "C" void* fn_0244bf60(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    fn_023fe510(storage, arg);
    *(const void**)((char*)storage + 12) = data_100b8810;
    return storage;
}

extern "C" void fn_0244bfc4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_0244c020(void*, void*) { return true; }

typedef unsigned char u8;

extern "C" void fn_023fe5b0(void*);

namespace {
struct Target {
    char unknown_0[0x26C];
    u8 flags;
};
struct TargetHolder {
    char unknown_0[0x38C];
    Target* target;
};
struct Holder {
    TargetHolder* owner;
};
} // namespace

extern "C" void fn_0244c028(void** object) {
    Target* target;

    fn_023fe5b0(object);
    target = (Target*)((TargetHolder*)((Holder*)object)->owner)->target;
    if (target != 0) {
        target->flags = (u8)(target->flags | 2);
    }
}

extern "C" void fn_023fe894(void*);

namespace {
struct FlaggedObject {
    unsigned char unknown_0[0x26C];
    unsigned char otherFlags : 6;
    unsigned char clearedFlag : 1;
    unsigned char lowFlag : 1;
};
} // namespace

extern "C" void fn_0244c074(char** self) {
    fn_023fe894(self);
    FlaggedObject* target = *(FlaggedObject**)(*self + 0x38C);
    if (target != 0) {
        target->clearedFlag = 0;
    }
}

extern "C" unsigned data_104c7e5c;

extern "C" float data_104c7e60;

extern "C" float data_104c7e64;

extern "C" unsigned data_104c7e68;

extern "C" const float data_100b8808;

extern "C" const float data_100b880c;

extern "C" void fn_0244c0c0() {
    data_104c7e5c = 0;
    data_104c7e60 = data_100b8808;
    data_104c7e64 = data_100b880c;
    data_104c7e68 = 0x8004efu;
}

extern "C" bool fn_0244c100(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0244c10c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0244c118(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0244c124(void*) { return false; }

extern "C" bool fn_0244c12c(void*) { return false; }

extern "C" bool fn_0244c134(void* p) { return true; }

extern "C" bool fn_0244c13c(void* p) { return false; }

extern "C" bool fn_0244c144(void* p) { return false; }

extern "C" bool fn_0244c14c(void*) { return true; }

extern "C" void fn_0244c154(void*) {}

extern "C" void* fn_0244c158(void*, void*) { return 0; }

extern "C" int fn_0244c160(const void*) { return 0; }

extern "C" bool fn_0244c168(void*, void*, void*) { return true; }

extern "C" void* fn_0244c170(const void*) { return 0; }

extern "C" bool fn_0244c178(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0244c18c(void*) {}

extern "C" void* fn_0244c190(const void*, unsigned int) { return 0; }

extern "C" bool fn_0244c198(void*, const void*) { return true; }
