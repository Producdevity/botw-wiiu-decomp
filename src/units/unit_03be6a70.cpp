typedef unsigned char u8;

extern "C" int fn_03c19088(void*);

extern "C" void fn_03c1942c(void*);

extern "C" unsigned char fn_03c2dabc(void);

namespace {
struct FlagMemberGate {
    char unknown_0[4];
    u8 flag;
    char unknown_5[0x887];
    char member[1];
};
} // namespace

extern "C" void fn_03be6920(void* object) {
    if (static_cast<FlagMemberGate*>(object)->flag != 0 && fn_03c2dabc() != 0 &&
        fn_03c19088(static_cast<FlagMemberGate*>(object)->member) != 0) {
        fn_03c1942c(static_cast<FlagMemberGate*>(object)->member);
    }
}
