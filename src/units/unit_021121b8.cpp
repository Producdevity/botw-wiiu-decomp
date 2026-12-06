#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_022f88cc(void*, const void*);

extern "C" unsigned char data_100241d8[];

extern "C" void* fn_02110504(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(144);
        if (!storage)
            return storage;
    }
    fn_022f88cc(storage, arg);
    *(const void**)((char*)storage + 12) = data_100241d8;
    return storage;
}

extern "C" void fn_022f89fc(void*, void*);

extern "C" void fn_037946f0(void*, int, int, int, int, float);

extern "C" float data_100241c4;

extern "C" int data_100241c8;

extern "C" void fn_02110568(void* object, void* context) {
    float value = data_100241c4;
    fn_037946f0(object, (int)&data_100241c8, 0, 0, 0, value);
    fn_022f89fc(object, context);
}

extern "C" bool fn_021105c8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021105d4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021105e0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021105ec(void*) { return false; }

extern "C" bool fn_021105f4(void*) { return false; }

extern "C" bool fn_021105fc(void* p) { return true; }

extern "C" bool fn_02110604(void*, void*) { return true; }

extern "C" bool fn_0211060c(void* p) { return false; }

extern "C" bool fn_02110614(void* p) { return false; }

extern "C" bool fn_0211061c(void*) { return true; }

extern "C" void fn_02110624(void*) {}

extern "C" void* fn_02110628(void*, void*) { return 0; }

extern "C" int fn_02110630(const void*) { return 0; }

extern "C" bool fn_02110638(void*, void*, void*) { return true; }

extern "C" void* fn_02110640(const void*) { return 0; }

extern "C" bool fn_02110648(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0211065c(void*) {}

extern "C" void* fn_02110660(const void*, unsigned int) { return 0; }

extern "C" bool fn_02110668(void*, const void*) { return true; }

extern "C" const float data_100241d4;

extern "C" float fn_02110670(void* p) { return data_100241d4; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048794c, data_10487950, data_100241b4, Pointer,
                            data_10487160, data_1048715c, data_100241a4, Pointer, data_10487130,
                            data_10487158, data_10024194, Token, data_10485ed4, data_10486d3c,
                            data_10024184, Token, data_10485ed0, data_10486d38, data_10024174);

extern "C" bool fn_0211067c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021107bc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void fn_021108f0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" void fn_021115a4(int a0) {}

extern "C" unsigned char data_10024370[];

extern "C" unsigned char data_100243a8[];

extern "C" unsigned char data_1002437c[];

extern "C" unsigned char data_10024390[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_030ea23c(void*, void*, void*);

struct BeamMove {
    unsigned char unknown_0[16];
    void* params[4];
};

extern "C" void fn_021115a8(BeamMove* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_10024370;
    if (true) {
        fn_030e9b44(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100243a8;
    }
    if (true) {
        fn_030e9b44(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1002437c;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10024390;
    }
    fn_030ea23c(self, &self->params[3], &key);
}

extern "C" int fn_021118a8(int value, void* object) { return (*(int*)((char*)object + 24)) & 1; }

extern "C" bool fn_0211222c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02112238(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02112244(void* p) { return false; }

extern "C" bool fn_0211224c(void* p) { return false; }

extern "C" bool fn_02112254(void* p) { return true; }

extern "C" bool fn_0211225c(void* p) { return false; }

extern "C" bool fn_02112264(void* p) { return false; }

extern "C" bool fn_0211226c(void* p) { return true; }

extern "C" void* fn_02112278(void*, void*) { return 0; }

extern "C" int fn_02112280(const void*) { return 0; }

extern "C" bool fn_02112288(void* p) { return true; }

extern "C" void* fn_02112290(const void*) { return 0; }

extern "C" bool fn_02112298(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021122ac(void*) {}

extern "C" void* fn_021122b0(const void*, unsigned int) { return 0; }

extern "C" bool fn_021122b8(void*, const void*) { return true; }

extern "C" const float data_1002436c;

extern "C" float fn_0211237c(void* p) { return data_1002436c; }
