#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0242a57c(void*, const void*);

extern "C" unsigned char data_100b6c00[];

extern "C" void* fn_024452e4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(60);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0242a57c(storage, a);
    *(const void**)((char*)storage + 12) = data_100b6c00;
    *(unsigned*)((char*)storage + 52) = 0;
    *(unsigned*)((char*)storage + 56) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02445354(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" unsigned char data_100b6bdc[];

extern "C" unsigned char data_100b6be4[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0242a698(void* arg0);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_02445580(void* self) {
    SafeString key;
    if (true) {
        fn_0242a698(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100b6bdc;
        fn_030e9b44(self, (char*)self + 52, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100b6be4;
    }
    fn_030e9d18(self, (char*)self + 56, &key);
}

extern "C" bool fn_02445824(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02445830(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0244583c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02445848(void*) { return false; }

extern "C" bool fn_02445850(void*) { return false; }

extern "C" bool fn_02445858(void* p) { return true; }

extern "C" bool fn_02445860(void* p) { return false; }

extern "C" bool fn_02445868(void* p) { return false; }

extern "C" bool fn_02445870(void*) { return true; }

extern "C" void fn_02445878(void*) {}

extern "C" void* fn_0244587c(void*, void*) { return 0; }

extern "C" int fn_02445884(const void*) { return 0; }

extern "C" bool fn_0244588c(void*, void*, void*) { return true; }

extern "C" void* fn_02445894(const void*) { return 0; }

extern "C" bool fn_0244589c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_024458b0(void*) {}

extern "C" void* fn_024458b4(const void*, unsigned int) { return 0; }

extern "C" bool fn_024458bc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(VanishRuntimeType, Token, data_1048ade4, data_1048ade8, data_100b6b7c,
                            Token, data_10487af8, data_10487afc, data_100b6b6c, Pointer,
                            data_104876f0, data_104876f4, data_100b6b5c, Token, data_10487388,
                            data_10487384, data_100b6b4c, Token, data_10487130, data_10487158,
                            data_100b6b3c, Pointer, data_10485ed4, data_10486d3c, data_100b6b2c,
                            Token, data_10485ed0, data_10486d38, data_100b6b1c);

extern "C" bool fn_024458c4(const void*, const RuntimeTag* other) {
    return VanishRuntimeType::isDerivedFrom(other);
}
