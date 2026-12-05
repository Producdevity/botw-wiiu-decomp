#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02403e38(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void fn_020cd3d0(void* object, unsigned flags);

extern "C" void fn_02403f70(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_020cd3d0, 0, 0>(object, release_flags);
}

extern "C" unsigned char data_100aae90[];

extern "C" unsigned char data_100aae88[];

extern "C" unsigned char data_100aae9c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_020cdb04(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" void fn_024040b0(void* self) {
    SafeString key;
    if (true) {
        if (true) {
            fn_020cdb04(self);
            key.vtable = &data_10263910;
            key.string = (const char*)data_100aae90;
            fn_030e9b44(self, (char*)self + 92, &key);
            key.vtable = &data_10263910;
            key.string = (const char*)data_100aae88;
        }
        fn_030e9aa8(self, (char*)self + 96, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100aae90;
        key.string = (const char*)data_100aae9c;
    }
    fn_030e9aa8(self, (char*)self + 104, &key);
}

extern "C" bool fn_0240414c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02404158(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02404164(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02404170(void* p) { return false; }

extern "C" bool fn_02404178(void* p) { return false; }

extern "C" bool fn_02404180(void* p) { return true; }

extern "C" bool fn_02404188(void* p) { return false; }

extern "C" bool fn_02404190(void* p) { return false; }

extern "C" bool fn_02404198(void* p) { return true; }

extern "C" void* fn_024041a4(void*, void*) { return 0; }

extern "C" int fn_024041ac(const void*) { return 0; }

extern "C" bool fn_024041b4(void* p) { return true; }

extern "C" void* fn_024041bc(const void*) { return 0; }

extern "C" bool fn_024041c4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_024041d8(void*) {}

extern "C" void* fn_024041dc(const void*, unsigned int) { return 0; }

extern "C" bool fn_024041e4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a9e0, data_1048a9e4, data_100aae74, Pointer,
                            data_10487514, data_10487510, data_100aae64, Pointer, data_10485ed4,
                            data_10486d3c, data_100aae54, Pointer, data_10485ed0, data_10486d38,
                            data_100aae44);

extern "C" bool fn_024041ec(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_022c5750(void* object, unsigned flags);

extern "C" void fn_024043cc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_022c5750, 0, 0>(object, release_flags);
}

extern "C" unsigned char data_100ab074[];

extern "C" unsigned char data_100ab06c[];

extern "C" unsigned char data_100ab080[];

extern "C" void fn_022c587c(void*);

extern "C" void fn_0240450c(void* self) {
    SafeString key;
    if (true) {
        if (true) {
            fn_022c587c(self);
            key.vtable = &data_10263910;
            key.string = (const char*)data_100ab074;
            fn_030e9b44(self, (char*)self + 36, &key);
            key.vtable = &data_10263910;
            key.string = (const char*)data_100ab06c;
        }
        fn_030e9aa8(self, (char*)self + 40, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100ab074;
        key.string = (const char*)data_100ab080;
    }
    fn_030e9aa8(self, (char*)self + 48, &key);
}

extern "C" bool fn_024045a8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024045b4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024045c0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_024045cc(void* p) { return false; }

extern "C" bool fn_024045d4(void* p) { return false; }

extern "C" bool fn_024045dc(void* p) { return true; }

extern "C" bool fn_024045e4(void* p) { return false; }

extern "C" bool fn_024045ec(void* p) { return false; }

extern "C" bool fn_024045f4(void* p) { return true; }

extern "C" void* fn_02404600(void*, void*) { return 0; }

extern "C" int fn_02404608(const void*) { return 0; }

extern "C" bool fn_02404610(void* p) { return true; }

extern "C" void* fn_02404618(const void*) { return 0; }

extern "C" bool fn_02404620(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02404634(void*) {}

extern "C" void* fn_02404638(const void*, unsigned int) { return 0; }

extern "C" bool fn_02404640(void*, const void*) { return true; }

extern "C" void fn_0240486c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_024048c8(void* p) { return true; }

extern "C" unsigned char data_100ab248[];

extern "C" unsigned char data_100ab240[];

extern "C" unsigned char data_100ab254[];

extern "C" void fn_022c4d7c(void*);

extern "C" void fn_024049b0(void* self) {
    SafeString key;
    if (true) {
        if (true) {
            fn_022c4d7c(self);
            key.vtable = &data_10263910;
            key.string = (const char*)data_100ab248;
            fn_030e9b44(self, (char*)self + 92, &key);
            key.vtable = &data_10263910;
            key.string = (const char*)data_100ab240;
        }
        fn_030e9aa8(self, (char*)self + 96, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100ab248;
        key.string = (const char*)data_100ab254;
    }
    fn_030e9aa8(self, (char*)self + 104, &key);
}

extern "C" bool fn_02404aac(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02404ab8(void* p) { return false; }

extern "C" bool fn_02404ac0(void* p) { return false; }

extern "C" bool fn_02404ac8(void* p) { return true; }

extern "C" bool fn_02404ad0(void* p) { return false; }

extern "C" bool fn_02404ad8(void* p) { return false; }

extern "C" bool fn_02404ae0(void* p) { return true; }

extern "C" void* fn_02404aec(void*, void*) { return 0; }

extern "C" int fn_02404af4(const void*) { return 0; }

extern "C" bool fn_02404afc(void* p) { return true; }

extern "C" void* fn_02404b04(const void*) { return 0; }

extern "C" bool fn_02404b0c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02404b20(void*) {}

extern "C" void* fn_02404b24(const void*, unsigned int) { return 0; }

extern "C" bool fn_02404b2c(void*, const void*) { return true; }

extern "C" bool fn_02404b34(void* p) { return true; }

extern "C" bool fn_02404b48(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_02404b5c, Token, data_1048aa00, data_1048aa04,
                            data_100ab22c, Token, data_1048a868, data_1048a86c, data_100ab21c,
                            Pointer, data_10487528, data_1048752c, data_100ab20c, Token,
                            data_10487520, data_10487524, data_100ab1fc, Token, data_10487130,
                            data_10487158, data_100ab1ec, Pointer, data_10485ed4, data_10486d3c,
                            data_100ab1dc, Token, data_10485ed0, data_10486d38, data_100ab1cc);

extern "C" bool fn_02404b5c(const void*, const RuntimeTag* other) {
    return RuntimeType_02404b5c::isDerivedFrom(other);
}
