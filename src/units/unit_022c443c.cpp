#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_10075108;

extern "C" void* fn_022c4680(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_022c40ec(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(140);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_022c4680(storage, a);
    *(const void**)((char*)storage + 12) = &data_10075108;
    if (!((char*)storage + 92))
        fn_0308e578(12);
    if (!((char*)storage + 104))
        fn_0308e578(36);
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022c4170(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_022c41cc(void* p) { return true; }

extern "C" void fn_022c4950(void* context);

extern "C" void fn_022c41d4(void* context);

extern "C" void fn_022c4284(void* context) {
    __schedule_barrier();
    fn_022c4950(context);
    fn_022c41d4(context);
}

extern "C" bool fn_022c4490(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022c449c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022c44a8(void* p) { return false; }

extern "C" bool fn_022c44b0(void* p) { return false; }

extern "C" bool fn_022c44b8(void* p) { return true; }

extern "C" bool fn_022c44c0(void* p) { return false; }

extern "C" bool fn_022c44c8(void* p) { return false; }

extern "C" bool fn_022c44d0(void* p) { return true; }

extern "C" void* fn_022c44dc(void*, void*) { return 0; }

extern "C" int fn_022c44e4(const void*) { return 0; }

extern "C" bool fn_022c44ec(void* p) { return true; }

extern "C" void* fn_022c44f4(const void*) { return 0; }

extern "C" bool fn_022c44fc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022c4510(void*) {}

extern "C" void* fn_022c4514(const void*, unsigned int) { return 0; }

extern "C" bool fn_022c451c(void*, const void*) { return true; }

extern "C" bool fn_022c4524(const unsigned char*) { return true; }

extern "C" bool fn_022c452c(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10489820, data_1048981c, data_100750dc, Pointer,
                            data_10487520, data_10487524, data_100750cc, Pointer, data_10487130,
                            data_10487158, data_100750bc, Token, data_10485ed4, data_10486d3c,
                            data_100750ac, Token, data_10485ed0, data_10486d38, data_1007509c);

extern "C" bool fn_022c4540(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
