#include "botw/teardown.h"

extern "C" bool fn_03c11f4c(void* object) {
    return (*(unsigned short*)((char*)object + 4)) != 0xfeff;
}

extern "C" bool fn_03c12060(void* p) { return false; }

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_03c12090(void*, void*);

extern "C" int data_103dbba0;

namespace {
struct Object {
    char padding_0[0xC];
    char member_c[1];
    char padding_d[0x207];
    int* value_214;
};
} // namespace

extern "C" void fn_03c120b8(void* object, int flags) {
    if (object != 0) {
        static_cast<Object*>(object)->value_214 = &data_103dbba0;
        fn_03c12090(static_cast<Object*>(object)->member_c, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

namespace {
struct InferredObject {
    unsigned int value;
};
} // namespace

extern "C" bool fn_03c124c0(const void* raw) {
    const InferredObject* object = static_cast<const InferredObject*>(raw);
    return object->value != 0;
}

extern "C" void* fn_03c124d0(void* object) { return (char*)object + (*(int*)((char*)object + 4)); }

extern "C" void* fn_03c124dc(void* object) { return (char*)object + (*(int*)((char*)object + 36)); }

extern "C" void* fn_03c12518(void* object) { return (char*)object + (*(int*)((char*)object + 44)); }

extern "C" void* fn_03c12554(void* object) { return (char*)object + (*(int*)((char*)object + 12)); }

extern "C" void* fn_03c12560(void* object) { return (char*)object + (*(int*)((char*)object + 20)); }

extern "C" void* fn_03c1256c(void* object) { return (char*)object + (*(int*)((char*)object + 28)); }

extern "C" void* fn_03c125a8(void* object) { return (char*)object + (*(int*)((char*)object + 52)); }

extern "C" unsigned fn_03c125e4(unsigned value) { return value >> 24; }

extern "C" void* fn_03c12e34(void* object) { return (char*)object + (*(int*)((char*)object + 16)); }

extern "C" void* fn_03c13268(void* object) { return (char*)object + (*(int*)((char*)object + 16)); }

extern "C" void* fn_03c13370(void* object) { return (char*)object + (*(int*)((char*)object + 4)); }

extern "C" void* fn_03c136f8(void* object) { return (char*)object + (*(int*)((char*)object + 60)); }

extern "C" void* fn_03c1386c(void* object) { return (char*)object + (*(int*)((char*)object + 20)); }

extern "C" void* fn_03c13d54(void* object) { return (char*)object + (*(int*)((char*)object + 16)); }

extern "C" void fn_03c14a58(unsigned int* output) {
    output[14] = 0u;
    output[15] = 0u;
    output[16] = 0u;
}

struct Opaque_03c14a6c {
    unsigned int* buffer;
    unsigned int unknown_04;
    char mode;
    bool active;
};

extern "C" void fn_03c14a58(unsigned int* output);

extern "C" void fn_03c14a6c(Opaque_03c14a6c* self) {
    if (self->buffer) {
        fn_03c14a58(self->buffer);
        self->buffer = 0;
    }
    self->mode = 47;
    self->active = false;
}

typedef int s32;

extern "C" void* fn_0308e578(unsigned);

extern "C" s32 data_103dba70;

namespace {
struct LargeVtableHolder {
    s32 value;
    unsigned char padding_4[0x204];
    s32* vtable;
};
} // namespace

extern "C" void fn_03c14b58(void* storage) {
    LargeVtableHolder* object = (LargeVtableHolder*)storage;
    if (object != 0 || (object = (LargeVtableHolder*)fn_0308e578(0x20CU), object != 0)) {
        object->value = 0;
        object->vtable = &data_103dba70;
    }
}

extern "C" void fn_03c14d28(void*);

struct ListNode;

extern "C" void fn_0420ce6c(ListNode*);

extern "C" struct ListNode data_1047f11c;

extern "C" int data_105983b0;

extern "C" int data_105a3f44;

extern "C" void* fn_03c14d70(void) {
    if (data_105a3f44 == 0) {
        ListNode* list = &data_1047f11c;
        int one = 1;
        data_105a3f44 = one;
        fn_03c14d28(&data_105983b0);
        fn_0420ce6c(list);
    }
    return &data_105983b0;
}

extern "C" void fn_03c14e84(void*, int);

extern "C" int fn_0421823c(void*, void*, int);

extern "C" void fn_03c14eb4(void* object) {
    int value;

    while (fn_0421823c((char*)object + 584, &value, 0) != 0) {
        fn_03c14e84(object, value);
    }
}

extern "C" int fn_03c15b94() { return 5376; }

extern "C" void fn_03c165a4(void* object, int value) { *(int*)((char*)object + 60) = value + 8; }

extern "C" void fn_03c166e8(void* object, int value) { *(int*)((char*)object + 56) = value + 8; }

extern "C" unsigned fn_03c16988(void* p) { return *(unsigned*)((char*)p + 140); }

extern "C" void fn_03c124a4(void*, void*);

extern "C" void fn_03c16db0(void* object, int flags) {
    if (object != 0) {
        fn_03c124a4(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_03c1712c(void* p) { return false; }

extern "C" void fn_03c17590(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03c0e660(void*, void*, void*);

namespace {
struct Entry {
    char padding_0[4];
    void* owner;
    char padding_8[0x10];
    char link[1];
};
struct Owner {
    char padding_0[0x18];
    char list[4];
    char link[0x1C];
    s32 count;
};
} // namespace

extern "C" void fn_03c17b70(void* owner, void* entry) {
    struct {
        s32 f8;
    } sp;
    Owner* list_owner = (Owner*)owner;
    Entry* list_entry = (Entry*)entry;

    list_entry->owner = owner;
    sp.f8 = (s32)list_owner->link;
    fn_03c0e660(list_owner->list, &sp.f8, list_entry->link);
    list_owner->count = list_owner->count + 1;
}

extern "C" void fn_03c17bc0(void* p, unsigned v) { *(unsigned*)((char*)p + 52) = v; }

extern "C" void fn_03c17df0(void*);

extern "C" struct ListNode data_1047f128;

extern "C" int data_1059a170;

extern "C" int data_105a3f48;

extern "C" void* fn_03c17f78(void) {
    int* initialized = &data_105a3f48;
    if (*initialized == 0) {
        ListNode* list = &data_1047f128;
        data_105a3f48 = 1;
        fn_03c17df0(&data_1059a170);
        fn_0420ce6c(list);
    }
    return &data_1059a170;
}

extern "C" void fn_04217fd4(void*, unsigned);

extern "C" s32 data_103dba98;

namespace {
struct Layout {
    char padding_0[0x34];
    s32* vtable;
};
} // namespace

extern "C" void fn_03c18c48(void* object, void* flags) {
    if (object != 0) {
        ((Layout*)object)->vtable = &data_103dba98;
        fn_04217fd4((char*)object + 8, 2U);
        if ((s32)flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" unsigned fn_03c19890(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" bool fn_03c1aefc(int value, int index) { return index != 0; }

extern "C" void fn_03c1c9e4(void*);

extern "C" int data_105a3f58;

extern "C" int data_105a3f50;

extern "C" void* fn_03c1ca68(void) {
    int needsInit = data_105a3f50 == 0;
    if (needsInit) {
        int one = 1;
        data_105a3f50 = one;
        fn_03c1c9e4(&data_105a3f58);
    }
    return &data_105a3f58;
}

extern "C" int data_1047f1d8;

extern "C" void fn_03c1d434(int value) { data_1047f1d8 = value; }

extern "C" void fn_03c1d5ec(void*);

extern "C" int data_10598388;

extern "C" int data_105a4398;

extern "C" void* fn_03c1d670(void) {
    int needsInit = data_105a4398 == 0;
    if (needsInit) {
        int one = 1;
        data_105a4398 = one;
        fn_03c1d5ec(&data_10598388);
    }
    return &data_10598388;
}

extern "C" void fn_03c1d7d4(void*) {}

extern "C" void fn_03c1e214(void*);

extern "C" int data_10598394;

extern "C" int data_105a439c;

extern "C" void* fn_03c1e2e4(void) {
    if (data_105a439c == 0) {
        void* instance = &data_10598394;
        data_105a439c = 1;
        fn_03c1e214(instance);
    }
    return &data_10598394;
}

extern "C" void fn_03c14cc0(void*);

extern "C" struct ListNode data_1047f140;

extern "C" int data_105991f0;

extern "C" int data_105a43a4;

extern "C" void* fn_03c1e3a8(void) {
    if (data_105a43a4 == 0) {
        data_105a43a4 = 1;
        void* instance = &data_105991f0;
        fn_03c14cc0(instance);
        ListNode* list = &data_1047f140;
        fn_0420ce6c(list);
    }
    return &data_105991f0;
}

extern "C" void fn_03c1e780(unsigned int* bits, unsigned int index) {
    unsigned int word = index >> 5;
    unsigned int mask = 1u << (index & 31);
    bits[word] |= mask;
}

extern "C" struct ListNode data_1047f14c;

extern "C" int data_10598870;

extern "C" int data_105a5038;

extern "C" void* fn_03c1f97c(void) {
    if (data_105a5038 == 0) {
        data_105a5038 = 1;
        ListNode* list = &data_1047f14c;
        fn_03c14d28(&data_10598870);
        fn_0420ce6c(list);
    }
    return &data_10598870;
}

extern "C" void fn_0420ce6c(ListNode* node);

extern "C" struct ListNode data_1047f158;

extern "C" int data_105996b0;

extern "C" int data_105a503c;

extern "C" void* fn_03c20a08(void) {
    if (data_105a503c == 0) {
        ListNode* list = &data_1047f158;
        int one = 1;
        data_105a503c = one;
        fn_03c14cc0(&data_105996b0);
        fn_0420ce6c(list);
    }
    return &data_105996b0;
}

namespace {
struct Table {
    unsigned char padding_0[0x2D0];
    int entries[1];
};
} // namespace

extern "C" void fn_03c20fd8(int table, int index, int value) {
    if (index > 0) {
        reinterpret_cast<Table*>(table)->entries[index] = value;
    }
}

extern "C" void fn_03c21620(void*);

extern "C" struct ListNode data_1047f164;

extern "C" int data_1059de20;

extern "C" int data_105a5040;

extern "C" void* fn_03c216b0(void) {
    if (data_105a5040 == 0) {
        ListNode* list = &data_1047f164;
        int one = 1;
        data_105a5040 = one;
        fn_03c21620(&data_1059de20);
        fn_0420ce6c(list);
    }
    return &data_1059de20;
}

extern "C" int fn_03c21708(int value, int index) { return index * 1244; }

extern "C" void fn_03c219ec(void*);

extern "C" struct ListNode data_1047f170;

extern "C" int data_1059e0b8;

extern "C" int data_105a5044;

extern "C" void* fn_03c21a74(void) {
    int initialized = data_105a5044;
    int needsInit = initialized == 0;
    if (needsInit) {
        data_105a5044 = 1;
        fn_03c219ec(&data_1059e0b8);
        fn_0420ce6c(&data_1047f170);
    }
    return &data_1059e0b8;
}

extern "C" int fn_03c21bb4(unsigned int kind) {
    int result = 2;
    switch (kind) {
    case 1:
        result = 0;
        break;
    case 2:
        result = 1;
        break;
    }
    return result;
}

extern "C" unsigned fn_03c226e8(unsigned value) { return value >> 16; }

extern "C" int fn_03c226f0(int value) { return value & 0xffff; }

namespace {
struct Link {
    char padding_0[0x10];
    int field_10;
    char padding_14[4];
    int field_18;
};

struct Source {
    char padding_0[0xC];
    Link* link;
    char padding_10[0x15C];
    int field_16C;
    char padding_170[0x16C];
    int field_2DC;
    char padding_2E0[0x10];
    int field_2F0;
};

struct Dest {
    int a;
    int b;
    int c;
    int d;
    int e;
};
} // namespace

extern "C" void fn_03c23ccc(void* source, void* dest) {
    static_cast<Dest*>(dest)->e = static_cast<Source*>(source)->field_2F0;
    static_cast<Dest*>(dest)->a = static_cast<Source*>(source)->field_16C;
    Link* link = static_cast<Source*>(source)->link;
    if (link != 0) {
        static_cast<Dest*>(dest)->b = link->field_18;
        static_cast<Dest*>(dest)->c = link->field_10;
        static_cast<Dest*>(dest)->d = static_cast<Source*>(source)->field_2DC;
        return;
    }
    static_cast<Dest*>(dest)->b = 0;
    static_cast<Dest*>(dest)->d = static_cast<Source*>(source)->field_2DC;
}

extern "C" void fn_0421827c(int value, int result);

extern "C" void fn_03c24318(int value, int index) { fn_0421827c(value + 92, index); }

extern "C" void fn_03c24320(char* self) {
    if (*(unsigned char*)(self + 2428) != 0)
        *(unsigned char*)(self + 2428) = 0;
}

extern "C" void fn_0434c018(void*);

extern "C" void fn_03c24338(unsigned char* object) {
    if (*object != 0) {
        fn_0434c018(object + 8);
        *object = 0;
    }
}

extern "C" void fn_03c25fa8(void* object, int value, int index) {
    *(unsigned char*)((char*)object + 340) = value;
    if (value) {
        *(unsigned short*)((char*)object + 354) = index;
    }
}

extern "C" void fn_03c2619c(void* object, int value, int index) {
    *(unsigned char*)((char*)object + 342) = value;
    if (value) {
        *(unsigned char*)((char*)object + 356) = index;
    }
}

extern "C" float fn_03c28908(void* object, int value) {
    return *(float*)((char*)object + (value << 2) + 140);
}

struct OwnedList;

struct OwnedListNode;

extern "C" void fn_03c0e68c(OwnedList* list, OwnedListNode* node);

extern "C" void fn_03c28918(void* object, void* other) {
    fn_03c0e68c((OwnedList*)((char*)object + 12), (OwnedListNode*)((char*)other + 648));
}

extern "C" void fn_03c28918(void*, void*);

extern "C" void fn_03c28924(void*, void*);

extern "C" void fn_03c2896c(void* object, void* other) {
    fn_03c28918(object, other);
    fn_03c28924(object, other);
}

extern "C" void fn_03c1b16c(void*, void*);

extern "C" void fn_03c289b0(void* object, void* other) {
    fn_03c28918(object, other);
    fn_03c1b16c(object, other);
}

extern "C" unsigned char fn_03c2a420(void* p) { return *((unsigned char*)p + 16); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" unsigned* fn_03c2c320(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(4));
    if (context) {
        context[0] = 0;
    }
    return context;
}

extern "C" void fn_03c2c3f4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03c24828(void*);

extern "C" void fn_03c2c3f4(void* object, unsigned flags);

extern "C" void fn_042181f4(void* object, unsigned flags);

extern "C" void fn_03c2c408(void* object, int flags) {
    if (object != 0) {
        fn_03c24828(object);
        fn_03c2c3f4(static_cast<char*>(object) + 1192, 2U);
        fn_042181f4(static_cast<char*>(object) + 584, 2U);
        fn_042181f4(static_cast<char*>(object) + 12, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_03c2c970(void* object) {
    *(int*)((char*)object + 16) = 0;
    *(int*)((char*)object + 20) = 0;
    *(int*)((char*)object + 24) = 0;
}

extern "C" void fn_03c2ca40(void* object) {
    *(int*)((char*)object + 16) = *(int*)((char*)object + 8);
}

extern "C" void fn_03c0e68c(OwnedList*, OwnedListNode*);

extern "C" void fn_03c2cc14(char* value, OwnedListNode* index) {
    fn_03c0e68c((OwnedList*)(value + 2404), index);
}

extern "C" void fn_03c2ce8c(char* self, float value) {
    if (value == *(float*)(self + 908))
        return;
    *(float*)(self + 908) = value;
    *(unsigned short*)(self + 896) |= 4;
}

extern "C" void fn_03c2ceac(void* p, unsigned v) {
    if (v == *(unsigned*)((char*)p + 912))
        return;
    *(unsigned*)((char*)p + 912) = v;
    *(unsigned short*)((char*)p + 896) |= 8;
}

extern "C" void fn_03c2cecc(void* p, unsigned v) {
    if (v == *(unsigned*)((char*)p + 916))
        return;
    *(unsigned*)((char*)p + 916) = v;
    *(unsigned short*)((char*)p + 896) |= 8;
}

extern "C" void fn_03c2ceec(char* self, float value) {
    if (value == *(float*)(self + 920))
        return;
    *(float*)(self + 920) = value;
    *(unsigned short*)(self + 896) |= 16;
}

extern "C" void fn_03c2d15c(void* p, unsigned v) {
    if (v == *(unsigned*)((char*)p + 932))
        return;
    *(unsigned*)((char*)p + 932) = v;
    *(unsigned short*)((char*)p + 896) |= 8;
}

extern "C" unsigned fn_03c2d380(void* p) { return *(unsigned*)((char*)p + 1224); }

extern "C" int fn_03c2d9f8(void* p) { return 16; }

extern "C" bool fn_03c2da94(void* p) { return false; }

extern "C" unsigned char fn_03c2da9c(void* p) { return *((unsigned char*)p + 1580); }

extern "C" int fn_03c2daa4(void* object) {
    return (*(int*)((char*)object + 136)) - (*(int*)((char*)object + 144));
}

extern "C" unsigned fn_03c2dab4(void* p) { return *(unsigned*)((char*)p + 148); }

extern "C" {
extern unsigned char data_1047f1dc;
}

extern "C" unsigned char fn_03c2dabc(void) { return data_1047f1dc; }

extern "C" unsigned char fn_03c2df24(void* p) { return *((unsigned char*)p + 16); }

extern "C" bool fn_03c2df2c(void* p) { return true; }

extern "C" unsigned fn_03c2df34(void* p) { return *(unsigned*)((char*)p + 136); }

extern "C" int fn_03c2ea8c() { return 1; }

extern "C" void fn_03c2ea94(void*) {}

extern "C" bool fn_03c2ea9c(void* p) { return true; }

extern "C" void fn_03c30838(void* object, int value, float x) {
    *(unsigned char*)((char*)object + 182) = value;
    *(float*)((char*)object + 196) = x;
}

extern "C" void fn_03c31394(void* object) {
    *(int*)((char*)object + 560) = 0;
    *(int*)((char*)object + 564) = 0;
}

extern "C" unsigned fn_03c31a74(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" void fn_03c31c28(void* object, int value, int index) {
    *(int*)((char*)object + 256) = value;
    *(int*)((char*)object + 260) = value + index;
}

extern "C" void* fn_03c3380c(void* object) { return (char*)object + (*(int*)((char*)object + 12)); }

extern "C" bool fn_03c33818(char** self) { return *(unsigned*)(*self + 8) >= 0x10200; }

extern "C" void fn_03c33a64(void* p, unsigned char v) { *((unsigned char*)p + 24) = v; }

extern "C" void fn_03c33d44(void*);

extern "C" int data_105b7f10;

extern "C" int data_105b7f30;

extern "C" void* fn_03c33dfc(void) {
    int initialized = data_105b7f30;
    if (initialized == 0) {
        data_105b7f30 = 1;
        fn_03c33d44(&data_105b7f10);
    }
    return &data_105b7f10;
}

extern "C" void* fn_03c344ec(void* object) { return (char*)object + (*(int*)((char*)object + 4)); }

extern "C" void* fn_03c344f8(void* object) { return (char*)object + (*(int*)((char*)object + 12)); }

extern "C" bool fn_03c3473c(char** self) { return *(unsigned*)(*self + 8) >= 0x10100; }

extern "C" void fn_03c350b4(int);

extern "C" void fn_03c35110(void* object) { fn_03c350b4(*(int*)((char*)object + 4)); }

extern "C" void fn_03c3516c(void* object) { fn_03c350b4(*(int*)((char*)object + 8)); }

extern "C" unsigned char data_103dc378[];

extern "C" short fn_03c354ec(int value) {
    const int offset = value << 1;
    return *(short*)(data_103dc378 + offset);
}

extern "C" void* fn_03c35ee8(void* object) { return (char*)object + (*(int*)((char*)object + 4)); }

extern "C" void* fn_03c35ef4(void* object) { return (char*)object + (*(int*)((char*)object + 12)); }

typedef signed char s8;

namespace {
struct Entity {
    char padding_0[0xC];
    void* parent;
    char padding_10[0xDE];
    s8 flag;
    char padding_EF[0x1A9];
    void** vtable;
};
} // namespace

extern "C" void fn_03c289b0(void*, void*);

extern "C" void fn_03c36c48(void* object, s8 flag) {
    Entity* entity = (Entity*)object;
    void* parent = entity->parent;
    entity->flag = flag;
    if (parent != 0) {
        fn_03c289b0(parent, entity);
    }
    ((s32 (*)(void*))entity->vtable[19])(object);
}

extern "C" void fn_03c37dc8(void* p) { *((unsigned char*)p + 232) = 1; }

extern "C" void fn_03c383cc(void* p, unsigned v) { *(unsigned*)((char*)p + 260) = v; }

extern "C" void fn_03c385d0(void* object, int value, int index) {
    *(unsigned char*)((char*)object + 238) = value;
    *(int*)((char*)object + 64) = index;
}

extern "C" float data_103dc08c;

extern "C" float fn_03c385dc(void* object, float x) {
    float value = data_103dc08c;
    *(float*)((char*)object + 268) = x >= 0.0f ? x : value;
    return x >= 0.0f ? x : value;
}

extern "C" void fn_03c386a0(void* object) {
    *(int*)((char*)object + 284) = *(int*)(*(char**)((char*)object + 12) + 76);
}

extern "C" void fn_03c386b0(void* p, unsigned v) { *(unsigned*)((char*)p + 304) = v; }

extern "C" void fn_03c386b8(void* p, float v) { *(float*)((char*)p + 316) = v; }

extern "C" void fn_03c386c0(void* object, int value, float x) {
    *(float*)((char*)object + (value << 2) + 320) = x;
}

extern "C" void fn_03c389c4(void* p, unsigned v) { *(unsigned*)((char*)p + 12) = v; }

extern "C" void fn_03c389cc(void* p) { *(int*)((char*)p + 12) = 0; }

extern "C" void fn_03c389d8(void* p, unsigned v) { *(unsigned*)((char*)p + 16) = v; }

extern "C" void fn_03c389e0(void* p, unsigned v) { *(unsigned*)((char*)p + 20) = v; }

extern "C" void fn_03c389e8(void* p) { *(int*)((char*)p + 20) = 0; }

extern "C" void* fn_03c39580(void* object) { return (char*)object + (*(int*)((char*)object + 16)); }

extern "C" void fn_03c3958c() {}

extern "C" void fn_03c39590(void* object) {
    void* self = object;
    if (self != 0 || (self = fn_0308e578(0xC)) != 0) {
        *(int*)((char*)self + 0) = 0;
        *(int*)((char*)self + 4) = 0;
        *(int*)((char*)self + 8) = 0;
    }
}

extern "C" bool fn_03c3a034(void* object) { return (*(int*)((char*)object + 668)) != 0; }

extern "C" void* fn_03c3a13c(void* object) { return (char*)object + (*(int*)((char*)object + 4)); }

extern "C" void* fn_03c3a148(void* object) { return (char*)object + (*(int*)((char*)object + 20)); }

extern "C" bool fn_03c3ac10(void* object) { return (*(int*)((char*)object + 668)) != 0; }

extern "C" bool fn_03c3b8dc(void* object) { return (*(int*)((char*)object + 668)) != 0; }

extern "C" void* fn_03c3c470(void* context) {
    if (!context)
        context = fn_0308e578(1);
    return context;
}

extern "C" void fn_03c3c49c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03c3c718(void* object, int value, float x) {
    *(unsigned char*)((char*)object + 60) = value;
    *(float*)((char*)object + 56) = x;
}

extern "C" void fn_03c3d25c(unsigned* state, const unsigned* input) {
    reinterpret_cast<unsigned*>(state[6])[0] = 1;
    reinterpret_cast<unsigned*>(state[6])[1] = input[1];
    reinterpret_cast<unsigned char*>(state[6])[8] = reinterpret_cast<unsigned char*>(state)[46];
    reinterpret_cast<unsigned*>(state[6])[3] = state[12];
    reinterpret_cast<unsigned*>(state[6])[4] = state[13];
    reinterpret_cast<unsigned*>(state[6])[5] = state[12];
    reinterpret_cast<unsigned*>(state[6])[6] = state[13];
    reinterpret_cast<unsigned*>(state[6])[7] = input[2];
    reinterpret_cast<unsigned*>(state[6])[8] = input[3];
    reinterpret_cast<unsigned*>(state[6])[9] = reinterpret_cast<unsigned*>(state[6])[8];
}

extern "C" int fn_03c3db68() { return 0; }

extern "C" void fn_03c40120(void* p, int v);

extern "C" void fn_03c40460(void* p) { *((unsigned char*)p + 37) = 1; }

extern "C" void fn_03c40588(void* object, int value, int index) {
    *(int*)((char*)object + 448) = value;
    *(int*)((char*)object + 452) = index;
}

extern "C" void fn_03c40680(void* p, float v) { *(float*)((char*)p + 408) = v; }

extern "C" void fn_03c40688(void* p, unsigned char v) { *((unsigned char*)p + 428) = v; }

extern "C" void fn_03c40690(void* p, unsigned char v) { *((unsigned char*)p + 400) = v; }

extern "C" void fn_03c410c4(void* p) { *((unsigned char*)p + 37) = 1; }

extern "C" void fn_03c41118(void* p, unsigned char v) { *((unsigned char*)p + 402) = v; }

extern "C" void fn_03c41120(void* p, unsigned char v) { *((unsigned char*)p + 401) = v; }
