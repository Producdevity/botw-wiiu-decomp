#include "botw/runtime_type_chain.h"

extern "C" int fn_032dd818() { return 1; }

extern "C" void* fn_0330c3ac(void* object);

extern "C" void* fn_032dd820(void* object) { return fn_0330c3ac(*(char**)object); }

extern "C" void* fn_0330c2b0(int);

extern "C" void fn_032dda48(void* object) { fn_0330c2b0(*(int*)object); }

extern "C" void fn_032ddc04() {}

extern "C" void fn_0330556c(void* entry);

extern "C" void fn_0379884c(void* owner, void* data);

namespace {
struct Vtable {
    char unknown_0[0x414];
    void* (*getEntry_414)(void*);
};

struct Owner {
    char unknown_0[0xE8];
    Vtable* vtable_e8;
};

struct ObjectVtable {
    char unknown_0[0x11C];
    int (*predicate_11c)(void*);
};

struct OwnerEntryVtableTarget {
    void* owner_0;
    char unknown_4[8];
    ObjectVtable* vtable_c;
    char unknown_10[0x10];
    char member_20[1];
};
} // namespace

extern "C" void fn_032ddc08(void* object) {
    void* owner = static_cast<OwnerEntryVtableTarget*>(object)->owner_0;
    void* entry = static_cast<Owner*>(owner)->vtable_e8->getEntry_414(owner);
    if (entry != 0) {
        fn_0330556c(entry);
    }
    if (static_cast<OwnerEntryVtableTarget*>(object)->vtable_c->predicate_11c(object) != 0) {
        fn_0379884c(owner, static_cast<OwnerEntryVtableTarget*>(object)->member_20);
    }
}

extern "C" unsigned data_1054d4bc;

extern "C" float data_1054d4c0;

extern "C" float data_1054d4c4;

extern "C" unsigned data_1054d4c8;

extern "C" const float data_102aacf4;

extern "C" const float data_102aacf8;

extern "C" void fn_032ddc94() {
    data_1054d4bc = 0;
    data_1054d4c0 = data_102aacf4;
    data_1054d4c4 = data_102aacf8;
    data_1054d4c8 = 0x8004efu;
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bd18, data_1048bd1c, data_102aacd8, Token,
                            data_10485ed8, data_10486e88, data_102aacc8, Token, data_10485ed0,
                            data_10486d38, data_102aacb8);

extern "C" bool fn_032ddcd4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
