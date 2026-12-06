#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int fn_026fc400(void* p) { return 11; }

extern "C" void fn_0383f67c(void*, void*);

extern "C" void fn_026fc8a8(char* object, void* other) { fn_0383f67c(object + 220, other); }

extern "C" void fn_026fc8b0(char* object, void* other) { fn_0383f67c(object + 236, other); }

extern "C" bool fn_026fca08(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" void fn_026fcaec(void* context);

extern "C" int fn_026fcce8(void* context) {
    fn_026fcaec(context);
    return true;
}

extern "C" void fn_0383e968(void*, int, int, int);

extern "C" int fn_0383f578(void*, int);

extern "C" int data_1011a408;

namespace {
struct Object {
    void* owner;
    char unknown_4[0xE8];
    char member[1];
};
} // namespace

extern "C" void fn_026fd38c(void** object) {
    if (fn_0383f578(((Object*)object)->member, 0) == 0) {
        fn_0383e968(((Object*)object)->owner, (int)&data_1011a408, 2,
                    (int)((Object*)object)->member);
    }
}

extern "C" int fn_026ff1b8(void* object) {
    char* field = *(char**)object + 1079;
    unsigned char flag = *field;
    return flag != 0;
}

extern "C" void fn_033993f4(int);

extern "C" void fn_02700c74(int value, int index) { fn_033993f4(index); }

typedef int s32;

extern "C" void fn_026fcd20(void*, void*);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" s32 data_1011a690;

extern "C" void fn_02701e84(void* object) {
    fn_026fcd20(object, 0);
    fn_037b8284(object, &data_1011a690, 0);
}

extern "C" bool fn_027074a0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027074ac(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027074b8(void* p) { return false; }

extern "C" bool fn_027074c0(void* p) { return false; }

extern "C" bool fn_027074c8(void* p) { return true; }

extern "C" bool fn_027074d0(void* p) { return false; }

extern "C" bool fn_027074d8(void* p) { return false; }

extern "C" bool fn_027074e0(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_027074f8(const void* object) {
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
    unsigned char unknown_0[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_02707500(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02707520(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02707528(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c848, data_1048c844, data_1011a298, Token,
                            data_10485ed8, data_10486e88, data_1011a278, Token, data_10485ed0,
                            data_10486d38, data_1011a268);

extern "C" bool fn_02707534(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
