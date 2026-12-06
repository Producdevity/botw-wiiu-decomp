#include "botw/ghs_intrinsics.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_1015fcf0;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_02596418(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0378c550(void*);

extern "C" void* fn_02902210(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(92);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02596418(storage, a);
    *(const void**)((char*)storage + 12) = &data_1015fcf0;
    void* member = (char*)storage + 76;
    if (!member)
        member = fn_0308e578(8);
    if (member) {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    fn_0378c550((char*)storage + 84);
    return storage;
}

extern "C" void fn_0308e6d0(void*);

struct ProcLink;

extern "C" void fn_0378c734(ProcLink*);

extern "C" void fn_037b7d90(void*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_0378c734((ProcLink*)((char*)object + 0x54));
        fn_037b7d90(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_029022ac(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_02902308(void* p) { return true; }

typedef int s32;

extern "C" void fn_025964c4(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_1015fcc8;

namespace {
struct Object {
    unsigned char unknown_0[0x4C];
    unsigned char member[1];
};

struct Registration {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_02902538(void* object) {
    Registration registration;

    fn_025964c4(object);
    registration.second = &data_10263910;
    registration.first = &data_1015fcc8;
    fn_030e9aa8(object, ((Object*)object)->member, &registration.first);
}

extern "C" unsigned data_104f019c;

extern "C" float data_104f01a0;

extern "C" float data_104f01a4;

extern "C" unsigned data_104f01a8;

extern "C" const float data_1015fce8;

extern "C" const float data_1015fcec;

extern "C" void fn_02902664() {
    data_104f019c = 0;
    data_104f01a0 = data_1015fce8;
    data_104f01a4 = data_1015fcec;
    data_104f01a8 = 0x8004efu;
}

extern "C" bool fn_029026a4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_029026b0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_029026bc(void* p) { return false; }

extern "C" bool fn_029026c4(void* p) { return false; }

extern "C" bool fn_029026cc(void* p) { return true; }

extern "C" bool fn_029026d4(void* p) { return false; }

extern "C" bool fn_029026dc(void* p) { return false; }

extern "C" bool fn_029026e4(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_029026fc(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

namespace {
struct PointerArray {
    unsigned int count;
    void* const* entries;
    bool contains(unsigned int index) const {
        return static_cast<unsigned int>(index) < static_cast<unsigned int>(count);
    }
};

struct ObjectFields {
    unsigned char storage[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_02902704(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02902724(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0290272c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02902738(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

typedef bool (*Query)(void*);

extern "C" bool fn_02902774(void* p) {
    void* const* vtable = *(void* const* const*)((char*)p + 12);
    return !((Query)vtable[83])(p);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048bbd8, data_1048bbdc, data_1015fc88, Pointer,
                            data_1048b288, data_1048b284, data_1015fc78, Pointer, data_10485ed8,
                            data_10486e88, data_1015fc68, Pointer, data_10485ed0, data_10486d38,
                            data_1015fc58);

extern "C" bool fn_029027a8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
