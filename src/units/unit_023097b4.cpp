#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_023066e4(void*, const void*);

extern "C" unsigned char data_100808f4[];

extern "C" void* fn_0230924c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(116);
        if (!storage)
            return storage;
    }
    fn_023066e4(storage, arg);
    *(const void**)((char*)storage + 12) = data_100808f4;
    return storage;
}

extern "C" bool fn_023092d0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023092dc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023092e8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023092f4(void*) { return false; }

extern "C" bool fn_023092fc(void*) { return false; }

extern "C" bool fn_02309304(void* p) { return true; }

extern "C" bool fn_0230930c(void*, void*) { return true; }

extern "C" bool fn_02309314(void* p) { return false; }

extern "C" bool fn_0230931c(void* p) { return false; }

extern "C" bool fn_02309324(void*) { return true; }

extern "C" void fn_0230932c(void*) {}

extern "C" void* fn_02309330(void*, void*) { return 0; }

extern "C" int fn_02309338(const void*) { return 0; }

extern "C" bool fn_02309340(void*, void*, void*) { return true; }

extern "C" void* fn_02309348(const void*) { return 0; }

extern "C" bool fn_02309350(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02309364(void*) {}

extern "C" void* fn_02309368(const void*, unsigned int) { return 0; }

extern "C" bool fn_02309370(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104892d0, data_104892d4, data_100808d8, Pointer,
                            data_10489128, data_1048912c, data_100808c8, Pointer, data_10487130,
                            data_10487158, data_100808b8, Token, data_10485ed4, data_10486d3c,
                            data_100808a8, Token, data_10485ed0, data_10486d38, data_10080898);

extern "C" bool fn_02309378(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023094b8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void* fn_022cc034(void*, const void*);

extern "C" unsigned char data_10080aa4[];

extern "C" void* fn_02309514(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(124);
        if (!storage)
            return storage;
    }
    fn_022cc034(storage, arg);
    *(const void**)((char*)storage + 12) = data_10080aa4;
    return storage;
}

extern "C" void fn_022cc174(void* object, unsigned flags);

extern "C" void fn_02309578(void* object, unsigned flags) {
    teardown::destroy<fn_022cc174, 0, 0>(object, flags);
}

extern "C" bool fn_02309808(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02309814(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02309820(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0230982c(void*) { return false; }

extern "C" bool fn_02309834(void*) { return false; }

extern "C" bool fn_0230983c(void* p) { return true; }

extern "C" bool fn_02309844(void* p) { return false; }

extern "C" bool fn_0230984c(void* p) { return false; }

extern "C" bool fn_02309854(void*) { return true; }

extern "C" void fn_0230985c(void*) {}

extern "C" void* fn_02309860(void*, void*) { return 0; }

extern "C" int fn_02309868(const void*) { return 0; }

extern "C" bool fn_02309870(void*, void*, void*) { return true; }

extern "C" void* fn_02309878(const void*) { return 0; }

extern "C" bool fn_02309880(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02309894(void*) {}

extern "C" void* fn_02309898(const void*, unsigned int) { return 0; }

extern "C" bool fn_023098a0(void*, const void*) { return true; }

extern "C" unsigned fn_023098b0(void* p) { return *(unsigned*)(*(char**)((char*)p + 16) + 0); }
