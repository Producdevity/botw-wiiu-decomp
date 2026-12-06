#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_022d2f54(void* object, unsigned flags);

extern "C" void fn_022dd864(void* object, unsigned flags) {
    teardown::destroy<fn_022d2f54, 0, 0>(object, flags);
}

namespace {
struct ValueResetOwner {
    char unknown_0[0xAC];
    int value_ac;
};
} // namespace

extern "C" int fn_022d2fcc(void);

extern "C" int fn_022dd8b8(void* self) {
    ValueResetOwner* object = static_cast<ValueResetOwner*>(self);
    if (fn_022d2fcc() == 0) {
        return 0;
    }
    object->value_ac = 0;
    return 1;
}

extern "C" void fn_022dd910(void* object);

extern "C" void fn_022d42b0(void* object, int flags);

extern "C" void fn_022dda74(void* object, int flags) {
    fn_022dd910(object);
    fn_022d42b0(object, flags);
}

extern "C" unsigned char data_10078508[];

extern "C" unsigned char data_10078534[];

extern "C" unsigned char data_10078518[];

extern "C" unsigned char data_10078524[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_022d78fc(void*);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

struct Fn022ddb28Self {
    unsigned char unknown_0[152];
    void* params[4];
};

extern "C" void fn_022ddb28(Fn022ddb28Self* self) {
    SafeString key;
    SafeString* k = &key;
    fn_022d78fc(self);
    key.vtable = &data_10263910;
    key.string = (const char*)data_10078508;
    if (true) {
        fn_030e9b44(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10078534;
    }
    if (true) {
        fn_030e9b44(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10078518;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10078524;
    }
    fn_030e9be0(self, &self->params[3], k);
}

extern "C" bool fn_022dde50(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022dde5c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022dde68(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022dde74(void* p) { return false; }

extern "C" bool fn_022dde7c(void* p) { return false; }

extern "C" bool fn_022dde84(void* p) { return true; }

extern "C" bool fn_022dde8c(void* p) { return false; }

extern "C" bool fn_022dde94(void* p) { return false; }

extern "C" bool fn_022dde9c(void* p) { return true; }

extern "C" void* fn_022ddea8(void*, void*) { return 0; }

extern "C" int fn_022ddeb0(const void*) { return 0; }

extern "C" bool fn_022ddeb8(void* p) { return true; }

extern "C" void* fn_022ddec0(const void*) { return 0; }

extern "C" bool fn_022ddec8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022ddedc(void*) {}

extern "C" void* fn_022ddee0(const void*, unsigned int) { return 0; }

extern "C" bool fn_022ddee8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048990c, data_10489910, data_100784f8, Pointer,
                            data_104898f0, data_104898ec, data_100784e8, Pointer, data_10485ed4,
                            data_10486d3c, data_100784d8, Pointer, data_10485ed0, data_10486d38,
                            data_100784c8);

extern "C" bool fn_022ddef0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
