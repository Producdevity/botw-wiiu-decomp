#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0242a57c(void*, const void*);

extern "C" unsigned char data_1003018c[];

extern "C" void* fn_02157460(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(52);
        if (!storage)
            return storage;
    }
    fn_0242a57c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1003018c;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021574c4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

namespace {
struct Actor {
    unsigned char unknown_0[0x364];
    int flags;
};
} // namespace

extern "C" void fn_0242a618(void*);

extern "C" void fn_0294e1d0(void*, void*, void*, void*);

extern "C" int fn_02b62ba8(void);

extern "C" void fn_02157520(void** holder) {
    fn_0242a618(holder);
    fn_0294e1d0(*holder, (void*)fn_02b62ba8(), 0, 0);
    Actor* actor = (Actor*)*holder;
    actor->flags |= 0x02000000;
}

extern "C" bool fn_021575cc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021575d8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021575e4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021575f0(void*) { return false; }

extern "C" bool fn_021575f8(void*) { return false; }

extern "C" bool fn_02157600(void* p) { return true; }

extern "C" bool fn_02157608(void* p) { return false; }

extern "C" bool fn_02157610(void* p) { return false; }

extern "C" bool fn_02157618(void*) { return true; }

extern "C" void fn_02157620(void*) {}

extern "C" void* fn_02157624(void*, void*) { return 0; }

extern "C" int fn_0215762c(const void*) { return 0; }

extern "C" bool fn_02157634(void*, void*, void*) { return true; }

extern "C" void* fn_0215763c(const void*) { return 0; }

extern "C" bool fn_02157644(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02157658(void*) {}

extern "C" void* fn_0215765c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02157664(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_0215766c, Token, data_10487e28, data_10487e2c,
                            data_10030174, Token, data_10487af8, data_10487afc, data_10030164,
                            Pointer, data_104876f0, data_104876f4, data_10030154, Token,
                            data_10487388, data_10487384, data_10030144, Token, data_10487130,
                            data_10487158, data_10030134, Pointer, data_10485ed4, data_10486d3c,
                            data_10030124, Token, data_10485ed0, data_10486d38, data_10030114);

extern "C" bool fn_0215766c(const void*, const RuntimeTag* other) {
    return RuntimeType_0215766c::isDerivedFrom(other);
}
