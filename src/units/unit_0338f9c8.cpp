#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/ghs_intrinsics.h"

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0338d74c(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_0338d820(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0338d834(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_0338d848(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" BufferedSafeString* fn_0338d91c(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_0338d9f0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0338da04(void* p) { return false; }

namespace {
struct VTable {
    char padding_0[0xC];
    int (*isFinished)();
};
} // namespace

extern "C" int fn_0338da0c(void** object) {
    VTable* vtable = (VTable*)*object;
    return vtable->isFinished() == 0;
}

extern "C" int fn_0338dc74(int unused, int value) {
    if (value == 0) {
        return 2;
    }
    return 0;
}

extern "C" bool fn_0338dc9c(void* p) { return false; }

extern "C" bool fn_0338dca4(void* p) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_102b80d8[];

extern "C" void* fn_0338dcac(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_102b80d8;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" bool fn_0338dd18(void*, void*) { return true; }

extern "C" void fn_0338dd38(void*) {}

extern "C" bool fn_0338dea4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0338dee8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0338def4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0338df00(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0338df0c(void*) { return false; }

extern "C" bool fn_0338df14(void*) { return false; }

extern "C" bool fn_0338df1c(void* p) { return true; }

extern "C" bool fn_0338df24(void* p) { return false; }

extern "C" bool fn_0338df2c(void* p) { return false; }

extern "C" bool fn_0338df34(void*) { return true; }

extern "C" void fn_0338df3c(void*) {}

extern "C" void* fn_0338df40(void*, void*) { return 0; }

extern "C" int fn_0338df48(const void*) { return 0; }

extern "C" bool fn_0338df50(void*, void*, void*) { return true; }

extern "C" void* fn_0338df58(const void*) { return 0; }

extern "C" bool fn_0338df60(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0338df74(void*) {}

extern "C" void* fn_0338df78(const void*, unsigned int) { return 0; }

extern "C" bool fn_0338e110(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fd3c, data_10493a04, data_102b80bc, Token,
                            data_10485ed4, data_10486d3c, data_102b80ac, Token, data_10485ed0,
                            data_10486d38, data_102b809c);

extern "C" bool fn_0338e118(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0338e1d4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" int data_102b8224;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0338e228(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_102b8224;
    void* member = (char*)storage + 16;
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

extern "C" bool fn_0338e528(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0338e534(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0338e540(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0338e54c(void* p) { return false; }

extern "C" bool fn_0338e554(void* p) { return false; }

extern "C" bool fn_0338e55c(void* p) { return true; }

extern "C" bool fn_0338e564(void* p) { return true; }

extern "C" bool fn_0338e56c(void* p) { return false; }

extern "C" bool fn_0338e574(void* p) { return false; }

extern "C" bool fn_0338e57c(void* p) { return true; }

extern "C" void* fn_0338e588(void*, void*) { return 0; }

extern "C" int fn_0338e590(const void*) { return 0; }

extern "C" bool fn_0338e598(void* p) { return true; }

extern "C" void* fn_0338e5a0(const void*) { return 0; }

extern "C" bool fn_0338e5a8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0338e5bc(void*) {}

extern "C" void* fn_0338e5c0(const void*, unsigned int) { return 0; }

extern "C" bool fn_0338e778(void*, const void*) { return true; }

extern "C" void fn_0338e844(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0338e930(void* p) { return true; }

extern "C" bool fn_0338ef70(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_0338efb4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_0338eff8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0338f004(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0338f010(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0338f01c(void* p) { return false; }

extern "C" bool fn_0338f024(void* p) { return false; }

extern "C" bool fn_0338f02c(void* p) { return true; }

extern "C" bool fn_0338f034(void* p) { return false; }

extern "C" bool fn_0338f03c(void* p) { return false; }

extern "C" bool fn_0338f044(void* p) { return true; }

extern "C" void* fn_0338f050(void*, void*) { return 0; }

extern "C" int fn_0338f058(const void*) { return 0; }

extern "C" bool fn_0338f060(void* p) { return true; }

extern "C" void* fn_0338f068(const void*) { return 0; }

extern "C" bool fn_0338f070(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0338f084(void*) {}

extern "C" void* fn_0338f088(const void*, unsigned int) { return 0; }

extern "C" bool fn_0338f3b0(void*, const void*) { return true; }

extern "C" void fn_0338f474(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void* data_1046e11c;

extern "C" void* data_1046e118;

extern "C" void fn_0338f5ec() {
    if (data_1046e11c) {
        void* p = data_1046e11c;
        data_1046e11c = 0;
        __schedule_barrier();
        (*(void (**)(void*, int))(*(char**)((char*)p + 12) + 12))(p, 2);
        if (data_1046e118) {
            void* q = data_1046e118;
            (*(void (**)(void*, int))(*(char**)((char*)q + 40) + 12))(q, 3);
        }
        data_1046e118 = 0;
    }
}

extern "C" void fn_0338f860() {}

extern "C" const unsigned char data_102b89a0[];

extern "C" const unsigned char data_102b89b0[];

extern "C" const unsigned char data_102b89c8[];

extern "C" void fn_03796418(void* object, unsigned flags);

extern "C" void fn_0338f93c(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table_1 = data_102b89a0;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 0) =
            dispatch_table_1;
        const unsigned char* const dispatch_table_2 = data_102b89b0;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 240) =
            dispatch_table_2;
        const unsigned char* const dispatch_table_3 = data_102b89c8;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 236) =
            dispatch_table_3;
        fn_03796418(object, 0);
        void* const memory = (flags & 1) ? object : 0;
        if (memory)
            fn_0308e6d0(memory);
    }
}

extern "C" unsigned data_1054f694;

extern "C" float data_1054f698;

extern "C" float data_1054f69c;

extern "C" unsigned data_1054f6a0;

extern "C" const float data_102b84ec;

extern "C" const float data_102b84f0;

extern "C" void fn_0338f9c8() {
    data_1054f694 = 0;
    data_1054f698 = data_102b84ec;
    data_1054f69c = data_102b84f0;
    data_1054f6a0 = 0x8004efu;
}

extern "C" bool fn_0338fa08(void* p) { return true; }
