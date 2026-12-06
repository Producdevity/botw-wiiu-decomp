#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" void* fn_0308e578(unsigned size);

extern "C" int data_10096160;

namespace {
struct Triple {
    int first;
    int second;
    int third;
};

struct ListSlotOwner {
    char unknown_0[0xC];
    int* vtable;
    Triple list;
    int flag;
};
} // namespace

extern "C" void* fn_02389fe8(void* self, const void* source) {
    if (self != 0 || (self = fn_0308e578(0x20)) != 0) {
        fn_0379468c(self, source);
        Triple* list = &static_cast<ListSlotOwner*>(self)->list;
        static_cast<ListSlotOwner*>(self)->vtable = &data_10096160;
        if (list != 0 || (list = (Triple*)fn_0308e578(sizeof(Triple))) != 0) {
            list->first = 0;
            list->second = 0;
            list->third = 0;
        }
        static_cast<ListSlotOwner*>(self)->flag = 0;
    }
    return self;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0238a078(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0238a0cc(void* p) { return true; }

extern "C" void fn_0238a0d4(void*);

extern "C" void fn_0378a24c(void*, void*);

extern "C" void fn_03796ed8(void*);

namespace {
struct Target {
    char unknown_0[0x54];
    unsigned char state;
    char unknown_55[0xF];
    int flags;
};
} // namespace

extern "C" void fn_0238a14c(void** object) {
    void* target = *object;
    if ((((Target*)target)->state != 3 && !(((Target*)target)->flags & 1)) != 0U) {
        fn_0238a0d4(object);
        fn_03796ed8(target);
        fn_0378a24c(target, 0);
    }
}

extern "C" unsigned char data_10096108[];

extern "C" unsigned char data_10096130[];

extern "C" unsigned char data_1009611c[];

extern "C" unsigned char data_10096148[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_030ea0cc(void*, void*, void*);

struct ReuseActorDelete {
    unsigned char unknown_0[16];
    void* params[4];
};

extern "C" void fn_0238a2d0(ReuseActorDelete* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_10096108;
    if (true) {
        fn_030e9d18(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10096130;
    }
    if (true) {
        fn_030e9d18(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1009611c;
    }
    if (true) {
        fn_030e9d18(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10096148;
    }
    fn_030ea0cc(self, &self->params[3], &key);
}

extern "C" bool fn_0238a3d8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0238a3e4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0238a3f0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0238a3fc(void* p) { return false; }

extern "C" bool fn_0238a404(void* p) { return false; }

extern "C" bool fn_0238a40c(void* p) { return true; }

extern "C" bool fn_0238a414(void* p) { return false; }

extern "C" bool fn_0238a41c(void* p) { return false; }

extern "C" bool fn_0238a424(void* p) { return true; }

extern "C" void* fn_0238a430(void*, void*) { return 0; }

extern "C" int fn_0238a438(const void*) { return 0; }

extern "C" bool fn_0238a440(void* p) { return true; }

extern "C" void* fn_0238a448(const void*) { return 0; }

extern "C" bool fn_0238a450(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0238a464(void*) {}

extern "C" void* fn_0238a468(const void*, unsigned int) { return 0; }

extern "C" bool fn_0238a470(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a348, data_1048a34c, data_100960c8, Token,
                            data_10485ed4, data_10486d3c, data_100960b8, Token, data_10485ed0,
                            data_10486d38, data_100960a8);

extern "C" bool fn_0238a478(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
