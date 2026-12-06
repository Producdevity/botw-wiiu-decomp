#include "botw/teardown.h"

extern "C" bool fn_03c11f4c(void* object) {
    return (*(unsigned short*)((char*)object + 4)) != 0xfeff;
}

extern "C" bool fn_03c12060(void* p) { return false; }

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_03c12090(void*, void*);

extern "C" int data_103dbba0;

namespace {
struct MemberValueDestroyTarget {
    char unknown_0[0xC];
    char member_c[1];
    char unknown_d[0x207];
    int* value_214;
};
} // namespace

extern "C" void fn_03c120b8(void* object, int flags) {
    if (object != 0) {
        static_cast<MemberValueDestroyTarget*>(object)->value_214 = &data_103dbba0;
        fn_03c12090(static_cast<MemberValueDestroyTarget*>(object)->member_c, 0);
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

namespace {
struct SizedHeader {
    unsigned char unknown_00[8];
    unsigned size;
};
} // namespace

extern "C" int fn_03c13704(void* object) {
    SizedHeader* header = static_cast<SizedHeader*>(object);
    return header->size >= 0x20200u;
}

namespace {
struct OffsetRecordAt4 {
    unsigned char unknown_00[4];
    unsigned short type;
    unsigned char unknown_06[2];
    int offset;
};
} // namespace

extern "C" void* fn_03c1384c(void* object) {
    OffsetRecordAt4* record = static_cast<OffsetRecordAt4*>(object);
    char* result = 0;
    if (record->type == 0x101)
        result = reinterpret_cast<char*>(record) + record->offset;
    return result;
}

extern "C" void* fn_03c1386c(void* object) { return (char*)object + (*(int*)((char*)object + 20)); }

extern "C" int fn_03c138ac(void* object) {
    SizedHeader* header = static_cast<SizedHeader*>(object);
    return header->size >= 0x20100u;
}

extern "C" int fn_03c138c8(void* object) {
    SizedHeader* header = static_cast<SizedHeader*>(object);
    return header->size >= 0x20100u;
}

extern "C" void* fn_03c13d54(void* object) { return (char*)object + (*(int*)((char*)object + 16)); }

namespace {
struct LookupEntry {
    unsigned short id;
    unsigned short unknown_02;
    int first;
    int second;
};
} // namespace

extern "C" LookupEntry* fn_03c149d0(void* table, unsigned id);

extern "C" int fn_03c14104(void* object) {
    unsigned short type = *static_cast<unsigned short*>(object);
    switch (type) {
    case 0x220C:
        return 0;
    case 0x220D:
        return 1;
    default:
        return 2;
    }
}

extern "C" int fn_03c14a00(void* table) { return fn_03c149d0(table, 0x2002)->first; }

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
    unsigned char unknown_4[0x204];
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

namespace {
struct FreeNode {
    FreeNode* next;
};
struct FreeStack {
    FreeNode* head;
};
} // namespace

extern "C" void fn_03c1596c(void* stack_ptr, void* node_ptr) {
    FreeStack* stack = static_cast<FreeStack*>(stack_ptr);
    FreeNode* node = static_cast<FreeNode*>(node_ptr);
    node->next = stack->head;
    stack->head = node;
}

extern "C" int fn_03c15b94() { return 5376; }

extern "C" int fn_03c1638c(void* table) { return fn_03c149d0(table, 0x2001)->first; }

extern "C" int fn_03c163b4(void* table) { return fn_03c149d0(table, 0x2001)->second; }

extern "C" void fn_03c165a4(void* object, int value) { *(int*)((char*)object + 60) = value + 8; }

extern "C" int fn_03c16698(void* table) { return fn_03c149d0(table, 0x2000)->first; }

extern "C" int fn_03c166c0(void* table) { return fn_03c149d0(table, 0x2000)->second; }

extern "C" void fn_03c166e8(void* object, int value) { *(int*)((char*)object + 56) = value + 8; }

extern "C" unsigned fn_03c16988(void* p) { return *(unsigned*)((char*)p + 140); }

extern "C" void fn_03c124a4(void*, void*);

namespace {
struct IdPair {
    unsigned char unknown_00[0x90];
    int value_90;
    int value_94;
    int value_98;
    int value_9c;
};
} // namespace

extern "C" void fn_03c16ba0(void* object, int first, int second) {
    IdPair* pair = static_cast<IdPair*>(object);
    int invalid = -1;
    pair->value_90 = first;
    pair->value_94 = second;
    pair->value_98 = invalid;
    pair->value_9c = invalid;
}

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
    char unknown_0[4];
    void* owner;
    char unknown_8[0x10];
    char link[1];
};
struct Owner {
    char unknown_0[0x18];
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
    char unknown_0[0x34];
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

namespace {
struct SlotRecord {
    unsigned char unknown_00[248];
};
struct SlotTable {
    unsigned char unknown_00[0x60];
    SlotRecord slots[1];
};
} // namespace

namespace {
struct ThreeBytes {
    unsigned char first;
    unsigned char unknown_01;
    unsigned char third;
};
} // namespace

extern "C" unsigned char fn_03c1c6f0(void* object) {
    ThreeBytes* bytes = static_cast<ThreeBytes*>(object);
    if (bytes->first != 0)
        return bytes->third;
    return 0;
}

extern "C" void* fn_03c1c9d4(void* table, int index) {
    return &static_cast<SlotTable*>(table)->slots[index];
}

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

namespace {
struct WeightedSum {
    unsigned char unknown_00[8];
    int value_8;
    int value_c;
    unsigned char unknown_10[8];
    int value_18;
};
} // namespace

extern "C" int fn_03c1ce10(void* object) {
    WeightedSum* sum = static_cast<WeightedSum*>(object);
    return sum->value_8 + sum->value_18 + sum->value_c * 3;
}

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

#include "botw/owned_list.h"

extern "C" void fn_03c0e68c(OwnedList* list, OwnedListNode* node);

extern "C" void fn_03c1d790(OwnedList* list, OwnedListNode* node) { fn_03c0e68c(list, node); }

extern "C" void fn_03c1d7d4(void*) {}

extern "C" void fn_03c1e214(void*);

extern "C" int data_10598394;

extern "C" int data_105a439c;

extern "C" int fn_03c1d7d8(int value, unsigned kind) {
    int result = -1;
    switch (kind) {
    case 0:
        result = value;
        break;
    case 1:
        result = value + 3;
        break;
    }
    return result;
}

extern "C" int fn_03c1d800(int value) {
    int remainder = value % 3;
    return remainder;
}

extern "C" int fn_03c1d820(int value) {
    int third = value / 3;
    return third;
}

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

namespace {
struct StatusFlags {
    unsigned char unknown_00[0x375];
    char value_375;
    unsigned char unknown_376;
    char value_377;
    unsigned char unknown_378[8];
    unsigned short flags;
};
} // namespace

extern "C" void fn_03c1e330(void* object) {
    StatusFlags* status = static_cast<StatusFlags*>(object);
    status->value_375 = 1;
    status->value_377 = 0;
    status->flags |= 1;
}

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

namespace {
struct StateNode {
    unsigned char unknown_00[0x18];
    int state;
    StateNode* next;
};
struct StateList {
    unsigned char unknown_00[0x1A4];
    StateNode* head;
    int count;
};
} // namespace

extern "C" void fn_03c1e400(void* object) {
    StateList* list = static_cast<StateList*>(object);
    StateNode* node = list->head;
    if (node != 0) {
        do {
            node->state = 3;
            node = node->next;
        } while (node != 0);
    }
    list->head = 0;
    list->count = 0;
}

extern "C" void fn_03c1e780(unsigned int* bits, unsigned int index) {
    unsigned int word = index >> 5;
    unsigned int mask = 1u << (index & 31);
    bits[word] |= mask;
}

extern "C" struct ListNode data_1047f14c;

extern "C" int data_10598870;

extern "C" int data_105a5038;

extern "C" void fn_03c1ea3c(void* object, unsigned char value) {
    StatusFlags* status = static_cast<StatusFlags*>(object);
    if (static_cast<unsigned char>(status->value_377) != value) {
        status->value_377 = value;
        status->flags |= 2;
    }
}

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

extern "C" void fn_03c20314(void* object);

extern "C" void fn_03c205cc(void* object) { fn_03c20314(object); }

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
    unsigned char unknown_0[0x2D0];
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

extern "C" void fn_0421820c(void* list, int first, int second);

namespace {
struct ListOwner {
    unsigned char unknown_00[0x28];
    char flag;
    unsigned char unknown_29[0x33];
    char list_5c;
};
} // namespace

extern "C" void fn_03c218d4(void* owner_ptr) {
    ListOwner* owner = static_cast<ListOwner*>(owner_ptr);
    owner->flag = 1;
    fn_0421820c(&owner->list_5c, 0, 1);
}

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

namespace {
struct LatchedByte {
    unsigned char unknown_00[0x97C];
    unsigned char latched;
    unsigned char unknown_97d;
    char value;
};
} // namespace

extern "C" int fn_03c21acc(void* object, char value) {
    LatchedByte* latch = static_cast<LatchedByte*>(object);
    if (latch->latched == 0) {
        latch->value = value;
        latch->latched = 1;
    }
    return 1;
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
    char unknown_0[0x10];
    int field_10;
    char unknown_14[4];
    int field_18;
};

struct Source {
    char unknown_0[0xC];
    Link* link;
    char unknown_10[0x15C];
    int field_16C;
    char unknown_170[0x16C];
    int field_2DC;
    char unknown_2e0[0x10];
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

extern "C" unsigned data_1047f17c;

extern "C" unsigned fn_03c26ba0() {
    unsigned* state = &data_1047f17c;
    unsigned seed = *state * 0x19660D + 0x3C6EF35F;
    *state = seed;
    return seed >> 16;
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

namespace {
struct RangeBlock {
    unsigned char unknown_00[16];
    char* end;
};
struct RangeRef {
    RangeBlock* block;
};
} // namespace

extern "C" int fn_03c2c960(void* ref_ptr) {
    RangeRef* ref = static_cast<RangeRef*>(ref_ptr);
    return ref->block->end - reinterpret_cast<char*>(ref->block);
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

namespace {
struct SlotArray {
    unsigned char unknown_00[0x1C8];
    int slots[16];
};
} // namespace

namespace {
struct ActiveFlags {
    unsigned char unknown_00[0x2F5];
    unsigned char blocked;
    unsigned char unknown_2f6[0x8A];
    int pending;
};
} // namespace

extern "C" int fn_03c2fab0(void* object) {
    ActiveFlags* flags = static_cast<ActiveFlags*>(object);
    if (flags->blocked == 0 && flags->pending != 0)
        return 1;
    return 0;
}

extern "C" int fn_03c30818(void* object, int index) {
    if (index <= 15)
        return static_cast<SlotArray*>(object)->slots[index];
    return 0;
}

extern "C" void fn_03c30838(void* object, int value, float x) {
    *(unsigned char*)((char*)object + 182) = value;
    *(float*)((char*)object + 196) = x;
}

extern "C" void fn_03c31394(void* object) {
    *(int*)((char*)object + 560) = 0;
    *(int*)((char*)object + 564) = 0;
}

extern "C" int fn_04217ff4(void* flag);

extern "C" int fn_03c31568(void* object) { return fn_04217ff4(static_cast<char*>(object) + 8) ^ 1; }

extern "C" unsigned fn_03c31a74(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" void fn_03c31c28(void* object, int value, int index) {
    *(int*)((char*)object + 256) = value;
    *(int*)((char*)object + 260) = value + index;
}

namespace {
struct CursorState {
    unsigned char unknown_00[0x2C];
    int value_2c;
    unsigned char unknown_30[0x20];
    int value_50;
    int value_54;
    unsigned unknown_58;
    char flag_5c;
};
} // namespace

namespace {
struct ModeState {
    unsigned char unknown_00;
    char enabled;
    unsigned char unknown_02[0x15A];
    char value_15c;
    unsigned char unknown_15d[3];
    int value_160;
    char value_164;
};
} // namespace

extern "C" void fn_03c31c38(void* object) {
    ModeState* state = static_cast<ModeState*>(object);
    int zero = 0;
    state->value_15c = zero;
    state->enabled = 1;
    state->value_164 = zero;
    state->value_160 = zero;
}

namespace {
struct TimerState {
    unsigned char unknown_00[0xB3];
    char flag;
    unsigned char unknown_b4[0x13C];
    float value_1f0;
    int position;
    int limit;
};
} // namespace

extern "C" LookupEntry* fn_03c31d88(void* table, unsigned id);

extern "C" int fn_03c31db8(void* table) { return fn_03c31d88(table, 0x6800)->first; }

extern "C" int fn_03c31e08(void* table) { return fn_03c31d88(table, 0x6801)->first; }

extern "C" void fn_03c320fc(void* object, int delta) {
    TimerState* state = static_cast<TimerState*>(object);
    int limit = state->limit;
    state->position += delta;
    if (state->position > limit)
        state->position = limit;
}

extern "C" int fn_03c33144(void* object) { return fn_04217ff4(static_cast<char*>(object) + 8) ^ 1; }

extern "C" void fn_03c333e4(void* object) {
    CursorState* state = static_cast<CursorState*>(object);
    state->value_2c = 0;
    state->flag_5c = 0;
    state->value_54 = 0;
    state->value_50 = 0;
}

extern "C" void* fn_03c3380c(void* object) { return (char*)object + (*(int*)((char*)object + 12)); }

extern "C" bool fn_03c33818(char** self) { return *(unsigned*)(*self + 8) >= 0x10200; }

extern "C" float data_103dc0c0[];

namespace {
struct ScaleHolder {
    unsigned char unknown_00[0x10];
    float scale;
};
} // namespace

extern "C" void fn_03c33a08(void* object, int index) {
    static_cast<ScaleHolder*>(object)->scale = data_103dc0c0[index];
}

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

namespace {
struct BackReference {
    unsigned char unknown_00[0x29C];
    void* owner_slot;
};
} // namespace

extern "C" void fn_03c3531c(void* slot_ptr) {
    void** slot = static_cast<void**>(slot_ptr);
    BackReference* owner = static_cast<BackReference*>(*slot);
    if (owner != 0) {
        if (owner->owner_slot == slot)
            owner->owner_slot = 0;
        *slot = 0;
    }
}

extern "C" void fn_03c354c4(void* slot_ptr) {
    void** slot = static_cast<void**>(slot_ptr);
    BackReference* owner = static_cast<BackReference*>(*slot);
    if (owner != 0) {
        if (owner->owner_slot == slot)
            owner->owner_slot = 0;
        *slot = 0;
    }
}

extern "C" short fn_03c354ec(int value) {
    const int offset = value << 1;
    return *(short*)(data_103dc378 + offset);
}

extern "C" void* fn_03c35ee8(void* object) { return (char*)object + (*(int*)((char*)object + 4)); }

extern "C" void* fn_03c35ef4(void* object) { return (char*)object + (*(int*)((char*)object + 12)); }

typedef signed char s8;

namespace {
struct Entity {
    char unknown_0[0xC];
    void* parent;
    char unknown_10[0xDE];
    s8 flag;
    char unknown_ef[0x1A9];
    void** vtable;
};
} // namespace

extern "C" void fn_03c289b0(void*, void*);

namespace {
struct TaggedRecord {
    unsigned char unknown_00[4];
    int type;
    char payload;
};
} // namespace

extern "C" void* fn_03c363b8(void* object) {
    TaggedRecord* record = static_cast<TaggedRecord*>(object);
    if (record->type == 0x21F)
        return &record->payload;
    return 0;
}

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

namespace {
struct KindByte {
    unsigned char unknown_00[0xF5];
    unsigned char kind;
};
} // namespace

extern "C" unsigned char fn_03c385ac(void* object) {
    KindByte* record = static_cast<KindByte*>(object);
    return record->kind == 1 || record->kind == 2;
}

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

namespace {
struct OffsetRecordAt0 {
    unsigned short type;
    unsigned char unknown_02[2];
    int offset;
};
} // namespace

extern "C" LookupEntry* fn_03c38b08(void* table, unsigned id);

extern "C" int fn_03c38b40(void* table) { return fn_03c38b08(table, 0x4001) != 0; }

extern "C" int fn_03c38b6c(void* table) { return fn_03c38b08(table, 0x4003) != 0; }

extern "C" int fn_03c38b98(void* table) { return fn_03c38b08(table, 0x4000)->second; }

extern "C" int fn_03c38bc0(void* table) { return fn_03c38b08(table, 0x4000)->first; }

extern "C" int fn_03c38be8(void* table) { return fn_03c38b08(table, 0x4001)->first; }

extern "C" int fn_03c38c10(void* table) { return fn_03c38b08(table, 0x4002)->first; }

extern "C" int fn_03c38c38(void* table) { return fn_03c38b08(table, 0x4003)->first; }

extern "C" void* fn_03c38c60(void* object) {
    OffsetRecordAt0* record = static_cast<OffsetRecordAt0*>(object);
    char* result = 0;
    if (record->type == 0x4100)
        result = reinterpret_cast<char*>(record) + record->offset;
    return result;
}

namespace {
struct OffsetRecordAt8 {
    unsigned char unknown_00[8];
    unsigned short type;
    unsigned char unknown_0a[2];
    int offset;
};
} // namespace

extern "C" void* fn_03c38c80(void* object) {
    OffsetRecordAt8* record = static_cast<OffsetRecordAt8*>(object);
    char* result = 0;
    if (record->type == 0x101)
        result = reinterpret_cast<char*>(record) + record->offset;
    return result;
}

namespace {
struct OffsetRecordAt10 {
    unsigned char unknown_00[16];
    unsigned short type;
    unsigned char unknown_12[2];
    int offset;
};
} // namespace

extern "C" void* fn_03c38ca0(void* object) {
    OffsetRecordAt10* record = static_cast<OffsetRecordAt10*>(object);
    char* result = 0;
    if (record->type == 0x101)
        result = reinterpret_cast<char*>(record) + record->offset;
    return result;
}

extern "C" void* fn_03c38d28(void* object) {
    OffsetRecordAt0* record = static_cast<OffsetRecordAt0*>(object);
    char* result = 0;
    if (record->type == 0x300)
        result = reinterpret_cast<char*>(record) + record->offset;
    return result;
}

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

namespace {
struct EnabledByte {
    unsigned char unknown_00[0xEC];
    unsigned char enabled;
    unsigned char unknown_ed[0x3D4];
    unsigned char value;
};
} // namespace

extern "C" unsigned char fn_03c3b2ec(void* object) {
    EnabledByte* bytes = static_cast<EnabledByte*>(object);
    if (bytes->enabled != 0)
        return bytes->value;
    return 0;
}

extern "C" bool fn_03c3b8dc(void* object) { return (*(int*)((char*)object + 668)) != 0; }

extern "C" void fn_03c3c358(void* object, int count, char flag, float value) {
    TimerState* state = static_cast<TimerState*>(object);
    state->value_1f0 = value;
    state->limit = count;
    state->position = 0;
    state->flag = flag;
}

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

extern "C" int fn_03c3eea4(void* self, int first, void* second, int third, int fourth, int fifth);

namespace {
struct LastIndexHolder {
    unsigned char unknown_00[0x2E4];
    unsigned count;
};
} // namespace

extern "C" unsigned char fn_03c3df4c(void* object, unsigned index) {
    LastIndexHolder* holder = static_cast<LastIndexHolder*>(object);
    return holder->count != 0 && index == holder->count - 1;
}

extern "C" int fn_03c3fd24(void* self, int first, void* second) {
    return fn_03c3eea4(self, first, second, 0, 0, 0);
}

extern "C" short data_105b87fe[];

extern "C" void fn_03c40028() {
    for (int i = 1; i <= 16; i++)
        data_105b87fe[i] = -1;
}

extern "C" void fn_03c40460(void* p) { *((unsigned char*)p + 37) = 1; }

extern "C" void fn_03c40588(void* object, int value, int index) {
    *(int*)((char*)object + 448) = value;
    *(int*)((char*)object + 452) = index;
}

extern "C" void fn_03c40680(void* p, float v) { *(float*)((char*)p + 408) = v; }

extern "C" void fn_03c40688(void* p, unsigned char v) { *((unsigned char*)p + 428) = v; }

extern "C" void fn_03c40690(void* p, unsigned char v) { *((unsigned char*)p + 400) = v; }

extern "C" short data_105b8800[];

extern "C" void fn_03c40cd8(int index, short value) { data_105b8800[index] = value; }

extern "C" void fn_03c410c4(void* p) { *((unsigned char*)p + 37) = 1; }

extern "C" void fn_03c41118(void* p, unsigned char v) { *((unsigned char*)p + 402) = v; }

extern "C" void fn_03c41120(void* p, unsigned char v) { *((unsigned char*)p + 401) = v; }

namespace {
struct PooledNode {
    unsigned char unknown_00[0x218];
    PooledNode* free_head;
    unsigned char unknown_21c[0x20];
    PooledNode* next_free;
};
} // namespace

namespace {
struct FourWords {
    int word_0;
    int word_4;
    int word_8;
    int word_c;
};
} // namespace

extern "C" void fn_03c41164(void* object) {
    FourWords* words = static_cast<FourWords*>(object);
    int zero = 0;
    words->word_0 = zero;
    words->word_4 = zero;
    words->word_8 = zero;
    words->word_c = zero;
}

extern "C" void fn_03c4140c(void* pool_ptr, void* node_ptr) {
    PooledNode* pool = static_cast<PooledNode*>(pool_ptr);
    PooledNode* node = static_cast<PooledNode*>(node_ptr);
    node->next_free = pool->free_head;
    pool->free_head = node;
}
