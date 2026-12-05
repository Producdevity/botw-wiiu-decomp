#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023ec9ac(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" unsigned char data_100a7944[];

extern "C" unsigned char data_100a7928[];

extern "C" unsigned char data_100a7930[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_022c4d7c(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" bool fn_030e9d18(const void*, void*, const void*);

extern "C" void fn_023eca08(void* self) {
    SafeString key;
    if (true) {
        if (true) {
            fn_022c4d7c(self);
            key.vtable = &data_10263910;
            key.string = (const char*)data_100a7944;
            fn_030e9b44(self, (char*)self + 92, &key);
            key.vtable = &data_10263910;
            key.string = (const char*)data_100a7928;
        }
        fn_030e9aa8(self, (char*)self + 96, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100a7944;
        key.string = (const char*)data_100a7930;
    }
    fn_030e9d18(self, (char*)self + 104, &key);
}

extern "C" bool fn_023ecd50(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_023ecd5c(void* p) { return false; }

extern "C" bool fn_023ecd64(void* p) { return false; }

extern "C" bool fn_023ecd6c(void* p) { return true; }

extern "C" bool fn_023ecd74(void* p) { return true; }

extern "C" bool fn_023ecd80(void* p) { return false; }

extern "C" bool fn_023ecd88(void* p) { return false; }

extern "C" bool fn_023ecd90(void* p) { return true; }

extern "C" void* fn_023ecd9c(void*, void*) { return 0; }

extern "C" int fn_023ecda4(const void*) { return 0; }

extern "C" bool fn_023ecdac(void* p) { return true; }

extern "C" void* fn_023ecdb4(const void*) { return 0; }

extern "C" bool fn_023ecdbc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023ecdd0(void*) {}

extern "C" void* fn_023ecdd4(const void*, unsigned int) { return 0; }

extern "C" bool fn_023ecddc(void*, const void*) { return true; }

extern "C" bool fn_023ecde8(void* p) { return true; }

extern "C" bool fn_023ecdfc(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_023ece10, Token, data_1048a878, data_1048a87c,
                            data_100a7918, Token, data_1048a868, data_1048a86c, data_100a7908,
                            Pointer, data_10487528, data_1048752c, data_100a78f8, Token,
                            data_10487520, data_10487524, data_100a78e8, Token, data_10487130,
                            data_10487158, data_100a78d8, Pointer, data_10485ed4, data_10486d3c,
                            data_100a78c8, Token, data_10485ed0, data_10486d38, data_100a78b8);

extern "C" bool fn_023ece10(const void*, const RuntimeTag* other) {
    return RuntimeType_023ece10::isDerivedFrom(other);
}
