#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023ebfe4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" int data_100a75c8;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_022c40ec(void* storage, const void* arg);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_023ec040(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(152);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_022c40ec(storage, a);
    *(const void**)((char*)storage + 12) = &data_100a75c8;
    *(int*)((char*)storage + 140) = 0;
    void* field = (char*)storage + 140;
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

extern "C" void fn_022c4170(void* object, unsigned flags);

extern "C" void fn_023ec0e0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_022c4170, 0, 0>(object, release_flags);
}

extern "C" unsigned char data_100a75b4[];

extern "C" unsigned char data_100a75ac[];

extern "C" void fn_022c4434(void*);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_023ec1a0(void* self) {
    SafeString key;
    if (true) {
        fn_022c4434(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100a75b4;
        fn_030e9d18(self, (char*)self + 140, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100a75ac;
    }
    fn_030e9aa8(self, (char*)self + 144, &key);
}

extern "C" bool fn_023ec28c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023ec298(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023ec2a4(void* p) { return false; }

extern "C" bool fn_023ec2ac(void* p) { return false; }

extern "C" bool fn_023ec2b4(void* p) { return true; }

extern "C" bool fn_023ec2bc(void* p) { return false; }

extern "C" bool fn_023ec2c4(void* p) { return false; }

extern "C" bool fn_023ec2cc(void* p) { return true; }

extern "C" void* fn_023ec2d8(void*, void*) { return 0; }

extern "C" int fn_023ec2e0(const void*) { return 0; }

extern "C" bool fn_023ec2e8(void* p) { return true; }

extern "C" void* fn_023ec2f0(const void*) { return 0; }

extern "C" bool fn_023ec2f8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023ec30c(void*) {}

extern "C" void* fn_023ec310(const void*, unsigned int) { return 0; }

extern "C" bool fn_023ec318(void*, const void*) { return true; }

extern "C" bool fn_023ec320(const unsigned char*) { return true; }

extern "C" bool fn_023ec328(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_023ec8ec(void*, const void*);

extern "C" unsigned char data_100a7780[];

extern "C" void* fn_023ec4bc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(108);
        if (!storage)
            return storage;
    }
    fn_023ec8ec(storage, arg);
    *(const void**)((char*)storage + 12) = data_100a7780;
    return storage;
}

extern "C" void fn_023ec9ac(void* object, unsigned flags);

extern "C" void fn_023ec520(void* object, unsigned flags) {
    teardown::destroy<fn_023ec9ac, 0, 0>(object, flags);
}

extern "C" bool fn_023ec628(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_023ec634(void*) { return false; }

extern "C" bool fn_023ec63c(void*) { return false; }

extern "C" bool fn_023ec644(void* p) { return true; }

extern "C" bool fn_023ec64c(void*, void*) { return true; }

extern "C" void fn_023ec654(void*) {}

extern "C" bool fn_023ec658(void* p) { return false; }

extern "C" bool fn_023ec660(void* p) { return false; }

extern "C" bool fn_023ec668(void*) { return true; }

extern "C" void fn_023ec670(void*) {}

extern "C" void* fn_023ec674(void*, void*) { return 0; }

extern "C" int fn_023ec67c(const void*) { return 0; }

extern "C" bool fn_023ec684(void*, void*, void*) { return true; }

extern "C" void* fn_023ec68c(const void*) { return 0; }

extern "C" bool fn_023ec694(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023ec6a8(void*) {}

extern "C" void* fn_023ec6ac(const void*, unsigned int) { return 0; }

extern "C" bool fn_023ec6b4(void*, const void*) { return true; }

extern "C" bool fn_023ec6c0(void* p) { return true; }

extern "C" bool fn_023ec6d4(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN8(Chain, Token, data_1048a880, data_1048a884, data_100a7768, Token,
                            data_1048a878, data_1048a87c, data_100a7758, Token, data_1048a868,
                            data_1048a86c, data_100a7748, Token, data_10487528, data_1048752c,
                            data_100a7738, Token, data_10487520, data_10487524, data_100a7728,
                            Token, data_10487130, data_10487158, data_100a7718, Pointer,
                            data_10485ed4, data_10486d3c, data_100a7708, Token, data_10485ed0,
                            data_10486d38, data_100a76f8);

extern "C" bool fn_023ec6e8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
