#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" void* fn_0308e578(unsigned size);

extern "C" int data_1008d6b8;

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
    unsigned char flag;
};
} // namespace

extern "C" void* fn_023563dc(void* self, const void* source) {
    if (self != 0 || (self = fn_0308e578(0x20)) != 0) {
        fn_0379468c(self, source);
        Triple* list = &static_cast<ListSlotOwner*>(self)->list;
        static_cast<ListSlotOwner*>(self)->vtable = &data_1008d6b8;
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

extern "C" void fn_0235646c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023564c0(void* p) { return true; }

extern "C" unsigned char data_1008d678[];

extern "C" unsigned char data_1008d680[];

extern "C" unsigned char data_1008d690[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" void fn_02356e14(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_1008d680;
            key.string = (const char*)data_1008d678;
            key_ref = &key;
            fn_030e9b44(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9be0(self, (char*)self + 20, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1008d690;
    }
    last_ref = key_ref;
    fn_030e9be0(self, (char*)self + 24, last_ref);
}

extern "C" bool fn_023570d0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023570dc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023570e8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023570f4(void* p) { return false; }

extern "C" bool fn_023570fc(void* p) { return false; }

extern "C" bool fn_02357104(void* p) { return true; }

extern "C" bool fn_0235710c(void* p) { return false; }

extern "C" bool fn_02357114(void* p) { return false; }

extern "C" bool fn_0235711c(void* p) { return true; }

extern "C" void* fn_02357128(void*, void*) { return 0; }

extern "C" int fn_02357130(const void*) { return 0; }

extern "C" bool fn_02357138(void* p) { return true; }

extern "C" void* fn_02357140(const void*) { return 0; }

extern "C" bool fn_02357148(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0235715c(void*) {}

extern "C" void* fn_02357160(const void*, unsigned int) { return 0; }

extern "C" bool fn_02357168(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a06c, data_1048a070, data_1008d644, Token,
                            data_10485ed4, data_10486d3c, data_1008d634, Token, data_10485ed0,
                            data_10486d38, data_1008d624);

extern "C" bool fn_02357170(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
