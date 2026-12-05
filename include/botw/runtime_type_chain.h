#ifndef BOTW_RUNTIME_TYPE_CHAIN_H
#define BOTW_RUNTIME_TYPE_CHAIN_H

#include "botw/runtime_tag_query.h"

// Runtime-type queries of the form "is other this class or one of its bases":
// one guarded runtime tag per class, compared from the most derived class up,
// as sead's SEAD_RTTI_OVERRIDE chains compile.
//
// Each class is a Pointer or Token (runtime_tag_query.h) over its guard, slot
// and vtable symbols. Levels return different types on purpose: GHS narrows
// the result at each conversion, so a TypeChainN fixes the level shapes of one
// family. In TypeChain5 the 0xff mask comes from converting the int result of
// Leaf up through Early, Cached and Masked, not from a mask in Leaf.
namespace runtime_type_chain {

using runtime_tag_query::Pointer;
using runtime_tag_query::Token;

template <class Class> struct Leaf {
    static int isDerivedFrom(const RuntimeTag* other) { return other == Class::address(); }
};

template <class Class> struct MaskedLeaf {
    static unsigned isDerivedFrom(const RuntimeTag* other) {
        return (other == Class::address()) & 0xffu;
    }
};

template <class Class> struct MaskedBoolLeaf {
    static bool isDerivedFrom(const RuntimeTag* other) {
        return (other == Class::address()) & 0xffu;
    }
};

template <class Class, class Base> struct Early {
    static unsigned isDerivedFrom(const RuntimeTag* other) {
        if (other == Class::address())
            return 1u;
        return Base::isDerivedFrom(other);
    }
};

template <class Class, class Base> struct EarlyTrue {
    static unsigned isDerivedFrom(const RuntimeTag* other) {
        if (other == Class::address())
            return true;
        return Base::isDerivedFrom(other);
    }
};

template <class Class, class Base> struct EarlyBool {
    static bool isDerivedFrom(const RuntimeTag* other) {
        if (other == Class::address())
            return true;
        return Base::isDerivedFrom(other);
    }
};

template <class Class, class Base> struct EarlyBoolResult {
    static bool isDerivedFrom(const RuntimeTag* other) {
        if (other == Class::address())
            return true;
        bool result = Base::isDerivedFrom(other);
        return result;
    }
};

template <class Class, class Base> struct EarlyBoolNonZero {
    static bool isDerivedFrom(const RuntimeTag* other) {
        if (other == Class::address())
            return true;
        return Base::isDerivedFrom(other) != 0;
    }
};

template <class Class, class Base> struct EarlyIs {
    static bool isDerivedFrom(const RuntimeTag* other) {
        if (Class::is(other))
            return true;
        return Base::isDerivedFrom(other);
    }
};

template <class Class, class Base> struct Cached {
    static bool isDerivedFrom(const RuntimeTag* other) {
        const RuntimeTag* cls = Class::address();
        if (other == cls)
            return true;
        return Base::isDerivedFrom(other);
    }
};

template <class Class, class Base> struct Masked {
    static unsigned isDerivedFrom(const RuntimeTag* other) {
        unsigned result = other == Class::address() ? 1u : Base::isDerivedFrom(other);
        return result & 0xffu;
    }
};

template <class Class, class Base> struct Select {
    static unsigned isDerivedFrom(const RuntimeTag* other) {
        return other == Class::address() ? 1u : Base::isDerivedFrom(other);
    }
};

template <class Class, class Base> struct SelectNonZero {
    static unsigned isDerivedFrom(const RuntimeTag* other) {
        return other == Class::address() ? 1u : Base::isDerivedFrom(other) != 0;
    }
};

template <class Class, class Base> struct SelectBool {
    static bool isDerivedFrom(const RuntimeTag* other) {
        return other == Class::address() ? true : Base::isDerivedFrom(other);
    }
};

template <class Class, class Base> struct SelectBoolResult {
    static bool isDerivedFrom(const RuntimeTag* other) {
        bool result = other == Class::address() ? true : Base::isDerivedFrom(other);
        return result;
    }
};

template <class Class, class Base> struct SelectBoolCached {
    static bool isDerivedFrom(const RuntimeTag* other) {
        const RuntimeTag* cls = Class::address();
        return other == cls ? true : Base::isDerivedFrom(other);
    }
};

template <class Class, class Base> struct SelectBoolResultCached {
    static bool isDerivedFrom(const RuntimeTag* other) {
        const RuntimeTag* cls = Class::address();
        bool result = other == cls ? true : Base::isDerivedFrom(other);
        return result;
    }
};

template <class Class, class Base> struct SelectBoolMasked {
    static bool isDerivedFrom(const RuntimeTag* other) {
        const RuntimeTag* cls = Class::address();
        return other == cls ? true : Base::isDerivedFrom(other) & 0xffu;
    }
};

// Class0 is the queried class and the last class the root of the hierarchy.
// TypeChain3 only names the three classes: its query is written inline in the
// function, because any wrapper level around it changes the code.
template <class C0, class C1, class C2> struct TypeChain3 {
    typedef C0 Class0;
    typedef C1 Class1;
    typedef C2 Class2;
};

template <class Class0, class Class1, class Class2>
struct TypeChain3Is : EarlyIs<Class0, EarlyTrue<Class1, MaskedBoolLeaf<Class2> > > {};

template <class Class0, class Class1, class Class2>
struct TypeChain3NonZero : EarlyBoolNonZero<Class0, EarlyTrue<Class1, MaskedLeaf<Class2> > > {};

template <class Class0, class Class1, class Class2, class Class3>
struct TypeChain4
    : EarlyBoolResult<Class0, SelectNonZero<Class1, SelectNonZero<Class2, MaskedLeaf<Class3> > > > {
};

template <class Class0, class Class1, class Class2, class Class3, class Class4>
struct TypeChain5
    : SelectNonZero<Class0, Masked<Class1, Cached<Class2, Early<Class3, Leaf<Class4> > > > > {};

template <class Class0, class Class1, class Class2, class Class3, class Class4, class Class5,
          class Class6>
struct TypeChain7
    : SelectNonZero<
          Class0,
          SelectBoolCached<
              Class1,
              SelectBoolResultCached<
                  Class2,
                  SelectBoolMasked<Class3,
                                   EarlyBoolNonZero<Class4, Early<Class5, Leaf<Class6> > > > > > > {
};

template <class Class0, class Class1, class Class2, class Class3, class Class4, class Class5,
          class Class6, class Class7>
struct TypeChain8
    : SelectNonZero<
          Class0,
          SelectNonZero<
              Class1,
              SelectBool<
                  Class2,
                  EarlyBool<Class3,
                            Select<Class4,
                                   SelectBoolResult<
                                       Class5, EarlyBool<Class6, MaskedLeaf<Class7> > > > > > > > {
};

} // namespace runtime_type_chain

#define RUNTIME_TYPE_DATA(guard, slot, vtable)                                                     \
    extern "C" unsigned guard;                                                                     \
    extern "C" RuntimeTag slot;                                                                    \
    extern "C" const RuntimeVTable vtable;

#define RUNTIME_TYPE(kind, guard, slot, vtable) ::runtime_type_chain::kind<&guard, &slot, &vtable>

// DECLARE_RUNTIME_TYPE_CHAINn(Chain, classes...) declares the data symbols of
// n classes and typedefs Chain to the matching TypeChain. A class is written:
// kind (Pointer or Token), guard, slot, vtable. The function stays explicit:
//   extern "C" bool fn_XXXXXXXX(const void*, const RuntimeTag* other) {
//       return Chain::isDerivedFrom(other);
//   }

#define DECLARE_RUNTIME_TYPE_CHAIN3(Chain, k0, g0, s0, v0, k1, g1, s1, v1, k2, g2, s2, v2)         \
    RUNTIME_TYPE_DATA(g0, s0, v0)                                                                  \
    RUNTIME_TYPE_DATA(g1, s1, v1)                                                                  \
    RUNTIME_TYPE_DATA(g2, s2, v2)                                                                  \
    typedef ::runtime_type_chain::TypeChain3<                                                      \
        RUNTIME_TYPE(k0, g0, s0, v0), RUNTIME_TYPE(k1, g1, s1, v1), RUNTIME_TYPE(k2, g2, s2, v2)>  \
        Chain

#define DECLARE_RUNTIME_TYPE_CHAIN3_IS(Chain, k0, g0, s0, v0, k1, g1, s1, v1, k2, g2, s2, v2)      \
    RUNTIME_TYPE_DATA(g0, s0, v0)                                                                  \
    RUNTIME_TYPE_DATA(g1, s1, v1)                                                                  \
    RUNTIME_TYPE_DATA(g2, s2, v2)                                                                  \
    typedef ::runtime_type_chain::TypeChain3Is<                                                    \
        RUNTIME_TYPE(k0, g0, s0, v0), RUNTIME_TYPE(k1, g1, s1, v1), RUNTIME_TYPE(k2, g2, s2, v2)>  \
        Chain

#define DECLARE_RUNTIME_TYPE_CHAIN3_NONZERO(Chain, k0, g0, s0, v0, k1, g1, s1, v1, k2, g2, s2, v2) \
    RUNTIME_TYPE_DATA(g0, s0, v0)                                                                  \
    RUNTIME_TYPE_DATA(g1, s1, v1)                                                                  \
    RUNTIME_TYPE_DATA(g2, s2, v2)                                                                  \
    typedef ::runtime_type_chain::TypeChain3NonZero<                                               \
        RUNTIME_TYPE(k0, g0, s0, v0), RUNTIME_TYPE(k1, g1, s1, v1), RUNTIME_TYPE(k2, g2, s2, v2)>  \
        Chain

#define DECLARE_RUNTIME_TYPE_CHAIN4(Chain, k0, g0, s0, v0, k1, g1, s1, v1, k2, g2, s2, v2, k3, g3, \
                                    s3, v3)                                                        \
    RUNTIME_TYPE_DATA(g0, s0, v0)                                                                  \
    RUNTIME_TYPE_DATA(g1, s1, v1)                                                                  \
    RUNTIME_TYPE_DATA(g2, s2, v2)                                                                  \
    RUNTIME_TYPE_DATA(g3, s3, v3)                                                                  \
    typedef ::runtime_type_chain::TypeChain4<                                                      \
        RUNTIME_TYPE(k0, g0, s0, v0), RUNTIME_TYPE(k1, g1, s1, v1), RUNTIME_TYPE(k2, g2, s2, v2),  \
        RUNTIME_TYPE(k3, g3, s3, v3)>                                                              \
        Chain

#define DECLARE_RUNTIME_TYPE_CHAIN5(Chain, k0, g0, s0, v0, k1, g1, s1, v1, k2, g2, s2, v2, k3, g3, \
                                    s3, v3, k4, g4, s4, v4)                                        \
    RUNTIME_TYPE_DATA(g0, s0, v0)                                                                  \
    RUNTIME_TYPE_DATA(g1, s1, v1)                                                                  \
    RUNTIME_TYPE_DATA(g2, s2, v2)                                                                  \
    RUNTIME_TYPE_DATA(g3, s3, v3)                                                                  \
    RUNTIME_TYPE_DATA(g4, s4, v4)                                                                  \
    typedef ::runtime_type_chain::TypeChain5<                                                      \
        RUNTIME_TYPE(k0, g0, s0, v0), RUNTIME_TYPE(k1, g1, s1, v1), RUNTIME_TYPE(k2, g2, s2, v2),  \
        RUNTIME_TYPE(k3, g3, s3, v3), RUNTIME_TYPE(k4, g4, s4, v4)>                                \
        Chain

#define DECLARE_RUNTIME_TYPE_CHAIN7(Chain, k0, g0, s0, v0, k1, g1, s1, v1, k2, g2, s2, v2, k3, g3, \
                                    s3, v3, k4, g4, s4, v4, k5, g5, s5, v5, k6, g6, s6, v6)        \
    RUNTIME_TYPE_DATA(g0, s0, v0)                                                                  \
    RUNTIME_TYPE_DATA(g1, s1, v1)                                                                  \
    RUNTIME_TYPE_DATA(g2, s2, v2)                                                                  \
    RUNTIME_TYPE_DATA(g3, s3, v3)                                                                  \
    RUNTIME_TYPE_DATA(g4, s4, v4)                                                                  \
    RUNTIME_TYPE_DATA(g5, s5, v5)                                                                  \
    RUNTIME_TYPE_DATA(g6, s6, v6)                                                                  \
    typedef ::runtime_type_chain::TypeChain7<                                                      \
        RUNTIME_TYPE(k0, g0, s0, v0), RUNTIME_TYPE(k1, g1, s1, v1), RUNTIME_TYPE(k2, g2, s2, v2),  \
        RUNTIME_TYPE(k3, g3, s3, v3), RUNTIME_TYPE(k4, g4, s4, v4), RUNTIME_TYPE(k5, g5, s5, v5),  \
        RUNTIME_TYPE(k6, g6, s6, v6)>                                                              \
        Chain

#define DECLARE_RUNTIME_TYPE_CHAIN8(Chain, k0, g0, s0, v0, k1, g1, s1, v1, k2, g2, s2, v2, k3, g3, \
                                    s3, v3, k4, g4, s4, v4, k5, g5, s5, v5, k6, g6, s6, v6, k7,    \
                                    g7, s7, v7)                                                    \
    RUNTIME_TYPE_DATA(g0, s0, v0)                                                                  \
    RUNTIME_TYPE_DATA(g1, s1, v1)                                                                  \
    RUNTIME_TYPE_DATA(g2, s2, v2)                                                                  \
    RUNTIME_TYPE_DATA(g3, s3, v3)                                                                  \
    RUNTIME_TYPE_DATA(g4, s4, v4)                                                                  \
    RUNTIME_TYPE_DATA(g5, s5, v5)                                                                  \
    RUNTIME_TYPE_DATA(g6, s6, v6)                                                                  \
    RUNTIME_TYPE_DATA(g7, s7, v7)                                                                  \
    typedef ::runtime_type_chain::TypeChain8<                                                      \
        RUNTIME_TYPE(k0, g0, s0, v0), RUNTIME_TYPE(k1, g1, s1, v1), RUNTIME_TYPE(k2, g2, s2, v2),  \
        RUNTIME_TYPE(k3, g3, s3, v3), RUNTIME_TYPE(k4, g4, s4, v4), RUNTIME_TYPE(k5, g5, s5, v5),  \
        RUNTIME_TYPE(k6, g6, s6, v6), RUNTIME_TYPE(k7, g7, s7, v7)>                                \
        Chain

#endif
