#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_100466fc[];

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_023fe8ec(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_021d1ee4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_023fe8ec(storage, a);
    *(const void**)((char*)storage + 12) = data_100466fc;
    void* member = (char*)storage + 24;
    if (!member)
        member = fn_0308e578(8);
    if (member) {
        int offset = 0;
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + offset) = data_10263a00;
    }
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021d1f80(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_021d1fd4(void* p) { return true; }

typedef int s32;

namespace {
struct OwnerValueRecord {
    void* owner;
    char unknown_4[0x1C];
    s32 value;
};
} // namespace

extern "C" void fn_023fec98(void*);

extern "C" void fn_0344a898(void*, void*);

extern "C" void* fn_037966a8(void*);

extern "C" void fn_021d20a0(void* self) {
    OwnerValueRecord* object = static_cast<OwnerValueRecord*>(self);
    s32 value;
    fn_023fec98(self);
    void* target = fn_037966a8(object->owner);
    if (target != 0) {
        value = object->value;
        fn_0344a898(target, &value);
    }
}

extern "C" unsigned data_104aa068;

extern "C" float data_104aa06c;

extern "C" float data_104aa070;

extern "C" unsigned data_104aa074;

extern "C" const float data_100466f4;

extern "C" const float data_100466f8;

extern "C" void fn_021d2140() {
    data_104aa068 = 0;
    data_104aa06c = data_100466f4;
    data_104aa070 = data_100466f8;
    data_104aa074 = 0x8004efu;
}

extern "C" bool fn_021d2180(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021d218c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021d2198(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021d21a4(void* p) { return false; }

extern "C" bool fn_021d21ac(void* p) { return false; }

extern "C" bool fn_021d21b4(void* p) { return true; }

extern "C" bool fn_021d21bc(void* p) { return false; }

extern "C" bool fn_021d21c4(void* p) { return false; }

extern "C" bool fn_021d21cc(void* p) { return true; }

extern "C" void* fn_021d21d8(void*, void*) { return 0; }

extern "C" int fn_021d21e0(const void*) { return 0; }

extern "C" bool fn_021d21e8(void* p) { return true; }

extern "C" void* fn_021d21f0(const void*) { return 0; }

extern "C" bool fn_021d21f8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021d220c(void*) {}

extern "C" void* fn_021d2210(const void*, unsigned int) { return 0; }

extern "C" bool fn_021d2218(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10488634, data_10488638, data_100466d8, Pointer,
                            data_10487388, data_10487384, data_100466c8, Pointer, data_10487130,
                            data_10487158, data_100466b8, Token, data_10485ed4, data_10486d3c,
                            data_100466a8, Token, data_10485ed0, data_10486d38, data_10046698);

extern "C" bool fn_021d2220(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
