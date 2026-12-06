#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0241304c(void*, void*);

extern "C" void fn_02b616bc(void*, void*);

extern "C" void* fn_037966a8(void*);

namespace {
struct OwnerFlagContext {
    void* owner;
    char unknown_4[0x6C];
    char field_70;
};
} // namespace

extern "C" void fn_02413178(void** object) {
    OwnerFlagContext* self = reinterpret_cast<OwnerFlagContext*>(object);
    fn_02b616bc(&self->field_70, fn_037966a8(self->owner));
    fn_0241304c(object, 0);
}

extern "C" unsigned char data_100adb58[];

extern "C" unsigned char data_100adb68[];

extern "C" unsigned char data_100adb4c[];

extern "C" unsigned char data_100adb44[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_022c4d7c(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

struct Fn024131c0Self {
    unsigned char unknown_0[92];
    void* params[4];
};

extern "C" void fn_024131c0(Fn024131c0Self* self) {
    SafeString key;
    SafeString* k = &key;
    fn_022c4d7c(self);
    key.vtable = &data_10263910;
    key.string = (const char*)data_100adb58;
    if (true) {
        fn_030e9be0(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100adb68;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100adb4c;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100adb44;
    }
    fn_030e9aa8(self, &self->params[3], k);
}

extern "C" bool fn_02413614(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02413620(void* p) { return false; }

extern "C" bool fn_02413628(void* p) { return false; }

extern "C" bool fn_02413630(void* p) { return true; }

extern "C" bool fn_02413638(void* p) { return true; }

extern "C" bool fn_02413640(void* p) { return false; }

extern "C" bool fn_02413648(void* p) { return false; }

extern "C" bool fn_02413650(void* p) { return true; }

extern "C" void* fn_0241365c(void*, void*) { return 0; }

extern "C" int fn_02413664(const void*) { return 0; }

extern "C" bool fn_0241366c(void* p) { return true; }

extern "C" void* fn_02413674(const void*) { return 0; }

extern "C" bool fn_0241367c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02413690(void*) {}

extern "C" void* fn_02413694(const void*, unsigned int) { return 0; }

extern "C" bool fn_0241369c(void*, const void*) { return true; }

extern "C" bool fn_024136a8(void* p) { return true; }

extern "C" bool fn_024136bc(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_024136d0, Token, data_1048aae0, data_1048aadc,
                            data_100adb04, Token, data_1048a868, data_1048a86c, data_100adaf4,
                            Pointer, data_10487528, data_1048752c, data_100adae4, Token,
                            data_10487520, data_10487524, data_100adad4, Token, data_10487130,
                            data_10487158, data_100adac4, Pointer, data_10485ed4, data_10486d3c,
                            data_100adab4, Token, data_10485ed0, data_10486d38, data_100adaa4);

extern "C" bool fn_024136d0(const void*, const RuntimeTag* other) {
    return RuntimeType_024136d0::isDerivedFrom(other);
}
