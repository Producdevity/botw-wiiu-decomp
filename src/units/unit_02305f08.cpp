#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_023066e4(void*, const void*);

extern "C" unsigned char data_1007f598[];

extern "C" void* fn_023055d0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(116);
        if (!storage)
            return storage;
    }
    fn_023066e4(storage, arg);
    *(const void**)((char*)storage + 12) = data_1007f598;
    return storage;
}

extern "C" bool fn_02305654(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02305660(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0230566c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02305678(void*) { return false; }

extern "C" bool fn_02305680(void*) { return false; }

extern "C" bool fn_02305688(void* p) { return true; }

extern "C" bool fn_02305690(void*, void*) { return true; }

extern "C" bool fn_02305698(void* p) { return false; }

extern "C" bool fn_023056a0(void* p) { return false; }

extern "C" bool fn_023056a8(void*) { return true; }

extern "C" void fn_023056b0(void*) {}

extern "C" void* fn_023056b4(void*, void*) { return 0; }

extern "C" int fn_023056bc(const void*) { return 0; }

extern "C" bool fn_023056c4(void*, void*, void*) { return true; }

extern "C" void* fn_023056cc(const void*) { return 0; }

extern "C" bool fn_023056d4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023056e8(void*) {}

extern "C" void* fn_023056ec(const void*, unsigned int) { return 0; }

extern "C" bool fn_023056f4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10489bc0, data_10489bc4, data_1007f574, Pointer,
                            data_10489128, data_1048912c, data_1007f564, Pointer, data_10487130,
                            data_10487158, data_1007f554, Token, data_10485ed4, data_10486d3c,
                            data_1007f544, Token, data_10485ed0, data_10486d38, data_1007f534);

extern "C" bool fn_023056fc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0230583c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" unsigned char data_1007f72c[];

extern "C" void* fn_02305898(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(116);
        if (!storage)
            return storage;
    }
    fn_023066e4(storage, arg);
    *(const void**)((char*)storage + 12) = data_1007f72c;
    return storage;
}

extern "C" bool fn_0230591c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02305928(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02305934(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02305940(void*) { return false; }

extern "C" bool fn_02305948(void*) { return false; }

extern "C" bool fn_02305950(void* p) { return true; }

extern "C" bool fn_02305958(void*, void*) { return true; }

extern "C" bool fn_02305960(void* p) { return false; }

extern "C" bool fn_02305968(void* p) { return false; }

extern "C" bool fn_02305970(void*) { return true; }

extern "C" void fn_02305978(void*) {}

extern "C" void* fn_0230597c(void*, void*) { return 0; }

extern "C" int fn_02305984(const void*) { return 0; }

extern "C" bool fn_0230598c(void*, void*, void*) { return true; }

extern "C" void* fn_02305994(const void*) { return 0; }

extern "C" bool fn_0230599c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023059b0(void*) {}

extern "C" void* fn_023059b4(const void*, unsigned int) { return 0; }

extern "C" bool fn_023059bc(void*, const void*) { return true; }

extern "C" void fn_02305b04(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" unsigned char data_1007f8bc[];

extern "C" void* fn_02305b60(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(116);
        if (!storage)
            return storage;
    }
    fn_023066e4(storage, arg);
    *(const void**)((char*)storage + 12) = data_1007f8bc;
    return storage;
}

extern "C" void fn_02305bc4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_02305c40(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02305c4c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02305c58(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02305c64(void*) { return false; }

extern "C" bool fn_02305c6c(void*) { return false; }

extern "C" bool fn_02305c74(void* p) { return true; }

extern "C" bool fn_02305c7c(void*, void*) { return true; }

extern "C" bool fn_02305c84(void* p) { return false; }

extern "C" bool fn_02305c8c(void* p) { return false; }

extern "C" bool fn_02305c94(void*) { return true; }

extern "C" void fn_02305c9c(void*) {}

extern "C" void* fn_02305ca0(void*, void*) { return 0; }

extern "C" int fn_02305ca8(const void*) { return 0; }

extern "C" bool fn_02305cb0(void*, void*, void*) { return true; }

extern "C" void* fn_02305cb8(const void*) { return 0; }

extern "C" bool fn_02305cc0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02305cd4(void*) {}

extern "C" void* fn_02305cd8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02305ce0(void*, const void*) { return true; }

extern "C" unsigned char data_1007fa54[];

extern "C" void* fn_02305e28(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(116);
        if (!storage)
            return storage;
    }
    fn_023066e4(storage, arg);
    *(const void**)((char*)storage + 12) = data_1007fa54;
    return storage;
}

extern "C" void fn_02305e8c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" unsigned data_104b6454;

extern "C" float data_104b6458;

extern "C" float data_104b645c;

extern "C" unsigned data_104b6460;

extern "C" const float data_1007fa4c;

extern "C" const float data_1007fa50;

extern "C" void fn_02305f08() {
    data_104b6454 = 0;
    data_104b6458 = data_1007fa4c;
    data_104b645c = data_1007fa50;
    data_104b6460 = 0x8004efu;
}

extern "C" bool fn_02305f48(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02305f54(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02305f60(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02305f6c(void*) { return false; }

extern "C" bool fn_02305f74(void*) { return false; }

extern "C" bool fn_02305f7c(void* p) { return true; }

extern "C" bool fn_02305f84(void*, void*) { return true; }

extern "C" bool fn_02305f8c(void* p) { return false; }

extern "C" bool fn_02305f94(void* p) { return false; }

extern "C" bool fn_02305f9c(void*) { return true; }

extern "C" void fn_02305fa4(void*) {}

extern "C" void* fn_02305fa8(void*, void*) { return 0; }

extern "C" int fn_02305fb0(const void*) { return 0; }

extern "C" bool fn_02305fb8(void*, void*, void*) { return true; }

extern "C" void* fn_02305fc0(const void*) { return 0; }

extern "C" bool fn_02305fc8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02305fdc(void*) {}

extern "C" void* fn_02305fe0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02305fe8(void*, const void*) { return true; }
