#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0209038c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_020903e8(void* p) { return true; }

extern "C" unsigned char data_100117a8[];

extern "C" unsigned char data_100117b8[];

extern "C" unsigned char data_100117b0[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_022f9758(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" bool fn_030e9d18(const void*, void*, const void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" void fn_020904f8(void* self) {
    SafeString key;
    if (true) {
        if (true) {
            fn_022f9758(self);
            key.vtable = &data_10263910;
            key.string = (const char*)data_100117a8;
            fn_030e9b44(self, (char*)self + 144, &key);
            key.vtable = &data_10263910;
            key.string = (const char*)data_100117b8;
        }
        fn_030e9d18(self, (char*)self + 148, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100117a8;
        key.string = (const char*)data_100117b0;
    }
    fn_030e9aa8(self, (char*)self + 152, &key);
}

extern "C" bool fn_02090698(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020906a4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020906b0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020906bc(void* p) { return false; }

extern "C" bool fn_020906c4(void* p) { return false; }

extern "C" bool fn_020906cc(void* p) { return true; }

extern "C" bool fn_020906d4(void* p) { return false; }

extern "C" bool fn_020906dc(void* p) { return false; }

extern "C" bool fn_020906e4(void* p) { return true; }

extern "C" void* fn_020906f0(void*, void*) { return 0; }

extern "C" int fn_020906f8(const void*) { return 0; }

extern "C" bool fn_02090700(void* p) { return true; }

extern "C" void* fn_02090708(const void*) { return 0; }

extern "C" bool fn_02090710(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02090724(void*) {}

extern "C" void* fn_02090728(const void*, unsigned int) { return 0; }

extern "C" bool fn_02090730(void*, const void*) { return true; }

extern "C" const float data_100117dc;

extern "C" float fn_02090738(void* p) { return data_100117dc; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10487168, data_10487164, data_10011788, Pointer,
                            data_10487160, data_1048715c, data_10011778, Pointer, data_10487130,
                            data_10487158, data_10011768, Token, data_10485ed4, data_10486d3c,
                            data_10011758, Token, data_10485ed0, data_10486d38, data_10011748);

extern "C" bool fn_02090744(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
