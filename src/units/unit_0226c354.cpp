#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0226b66c(const unsigned char*) { return true; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0226b674(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0230afec(void*, const void*);

extern "C" unsigned char data_1006780c[];

extern "C" void* fn_0226b6d0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(136);
        if (!storage)
            return storage;
    }
    fn_0230afec(storage, arg);
    *(const void**)((char*)storage + 12) = data_1006780c;
    return storage;
}

typedef int s32;

typedef float f32;

extern "C" void fn_0230b0cc(void*, void*);

extern "C" void fn_037946f0(void*, int, int, int, int, float);

extern "C" f32 data_100677f8;

extern "C" s32 data_100677fc;

extern "C" void fn_0226b738(void* object, void* context) {
    fn_0230b0cc(object, context);
    fn_037946f0(object, (s32)&data_100677fc, 0, 0, 0, data_100677f8);
}

extern "C" bool fn_0226b794(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0226b7a0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0226b7ac(void*) { return false; }

extern "C" bool fn_0226b7b4(void*) { return false; }

extern "C" bool fn_0226b7bc(void* p) { return true; }

extern "C" bool fn_0226b7c4(void* p) { return false; }

extern "C" bool fn_0226b7cc(void* p) { return false; }

extern "C" bool fn_0226b7d4(void*) { return true; }

extern "C" void fn_0226b7dc(void*) {}

extern "C" void* fn_0226b7e0(void*, void*) { return 0; }

extern "C" int fn_0226b7e8(const void*) { return 0; }

extern "C" bool fn_0226b7f0(void*, void*, void*) { return true; }

extern "C" void* fn_0226b7f8(const void*) { return 0; }

extern "C" bool fn_0226b800(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0226b814(void*) {}

extern "C" void* fn_0226b818(const void*, unsigned int) { return 0; }

extern "C" bool fn_0226b820(void*, const void*) { return true; }

extern "C" bool fn_0226b828(const unsigned char*) { return true; }

extern "C" void fn_0230b068(void* object, unsigned flags);

extern "C" void fn_0226b9b0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0230b068, 0, 0>(object, release_flags);
}

extern "C" bool fn_0226bac8(void* p) { return true; }

extern "C" bool fn_0226c57c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0226c588(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0226c594(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0226c5a0(void* p) { return false; }

extern "C" bool fn_0226c5a8(void* p) { return false; }

extern "C" bool fn_0226c5b0(void* p) { return true; }

extern "C" bool fn_0226c5b8(void* p) { return false; }

extern "C" bool fn_0226c5c0(void* p) { return false; }

extern "C" bool fn_0226c5c8(void* p) { return true; }

extern "C" void* fn_0226c5d4(void*, void*) { return 0; }

extern "C" int fn_0226c5dc(const void*) { return 0; }

extern "C" bool fn_0226c5e4(void* p) { return true; }

extern "C" void* fn_0226c5ec(const void*) { return 0; }

extern "C" bool fn_0226c5f4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0226c608(void*) {}

extern "C" void* fn_0226c60c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0226c614(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489260, data_1048925c, data_10067940, Token,
                            data_10485ed4, data_10486d3c, data_10067930, Token, data_10485ed0,
                            data_10486d38, data_10067920);

extern "C" bool fn_0226c61c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" unsigned fn_0226c6d8(void* p) { return *(unsigned*)(*(char**)((char*)p + 20) + 0); }

extern "C" void fn_0226c6e8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}
