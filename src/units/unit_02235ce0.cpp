#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02233d70(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02233eac(void* p) { return true; }

extern "C" bool fn_02234290(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0223429c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022342a8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022342b4(void* p) { return false; }

extern "C" bool fn_022342bc(void* p) { return false; }

extern "C" bool fn_022342cc(void* p) { return false; }

extern "C" bool fn_022342d4(void* p) { return false; }

extern "C" bool fn_022342dc(void* p) { return true; }

extern "C" void* fn_022342e8(void*, void*) { return 0; }

extern "C" int fn_022342f0(const void*) { return 0; }

extern "C" bool fn_022342f8(void* p) { return true; }

extern "C" void* fn_02234300(const void*) { return 0; }

extern "C" bool fn_02234308(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0223431c(void*) {}

extern "C" void* fn_02234320(const void*, unsigned int) { return 0; }

extern "C" bool fn_022344dc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488eec, data_10488ef0, data_1005d854, Token,
                            data_10485ed4, data_10486d3c, data_1005d844, Token, data_10485ed0,
                            data_10486d38, data_1005d834);

extern "C" bool fn_022344e4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_0223469c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_022347d4(void* p) { return true; }

extern "C" bool fn_02234bb8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02234bc4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02234bd0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02234bdc(void* p) { return false; }

extern "C" bool fn_02234be4(void* p) { return false; }

extern "C" bool fn_02234bf4(void* p) { return false; }

extern "C" bool fn_02234bfc(void* p) { return false; }

extern "C" bool fn_02234c04(void* p) { return true; }

extern "C" void* fn_02234c10(void*, void*) { return 0; }

extern "C" int fn_02234c18(const void*) { return 0; }

extern "C" bool fn_02234c20(void* p) { return true; }

extern "C" void* fn_02234c28(const void*) { return 0; }

extern "C" bool fn_02234c30(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02234c44(void*) {}

extern "C" void* fn_02234c48(const void*, unsigned int) { return 0; }

extern "C" bool fn_02234e04(void*, const void*) { return true; }

extern "C" void fn_02234fc4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02235130(void* p) { return true; }

extern "C" bool fn_02235514(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02235520(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0223552c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02235538(void* p) { return false; }

extern "C" bool fn_02235540(void* p) { return false; }

extern "C" bool fn_02235550(void* p) { return false; }

extern "C" bool fn_02235558(void* p) { return false; }

extern "C" bool fn_02235560(void* p) { return true; }

extern "C" void* fn_0223556c(void*, void*) { return 0; }

extern "C" int fn_02235574(const void*) { return 0; }

extern "C" bool fn_0223557c(void* p) { return true; }

extern "C" void* fn_02235584(const void*) { return 0; }

extern "C" bool fn_0223558c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022355a0(void*) {}

extern "C" void* fn_022355a4(const void*, unsigned int) { return 0; }

extern "C" bool fn_02235760(void*, const void*) { return true; }

extern "C" void fn_022358e8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02235a34(void* p) { return true; }

extern "C" unsigned data_104ae658;

extern "C" float data_104ae65c;

extern "C" float data_104ae660;

extern "C" unsigned data_104ae664;

extern "C" const float data_1005dd58;

extern "C" const float data_1005dd5c;

extern "C" void fn_02235ce0() {
    data_104ae658 = 0;
    data_104ae65c = data_1005dd58;
    data_104ae660 = data_1005dd5c;
    data_104ae664 = 0x8004efu;
}

extern "C" void fn_02235d34(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_02235e1c(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0200bfcc((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" bool fn_02235ef0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02235efc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02235f08(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02235f14(void* p) { return false; }

extern "C" bool fn_02235f1c(void* p) { return false; }

extern "C" bool fn_02235f2c(void* p) { return false; }

extern "C" bool fn_02235f34(void* p) { return false; }

extern "C" bool fn_02235f3c(void* p) { return true; }

extern "C" void* fn_02235f48(void*, void*) { return 0; }

extern "C" int fn_02235f50(const void*) { return 0; }

extern "C" bool fn_02235f58(void* p) { return true; }

extern "C" void* fn_02235f60(const void*) { return 0; }

extern "C" bool fn_02235f68(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02235f7c(void*) {}

extern "C" void* fn_02235f80(const void*, unsigned int) { return 0; }

extern "C" bool fn_0223613c(void*, const void*) { return true; }
