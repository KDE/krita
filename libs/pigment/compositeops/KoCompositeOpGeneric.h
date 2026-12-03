/*
 * SPDX-FileCopyrightText: 2011 Silvio Heinrich <plassy@web.de>
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
*/
#ifndef _KOCOMPOSITEOP_GENERIC_H_
#define _KOCOMPOSITEOP_GENERIC_H_

#include <KoConfig.h>

#include "KoCompositeOpBase.h"
#include "KoCompositeOpGenericFunctorBase.h"

namespace detail {

/**
 * A special class to convert old-style composite function into a functor
 * with clamping properties
 */

template <class Traits,
          typename Traits::channels_type compositeFunc(typename Traits::channels_type, typename Traits::channels_type)>
struct CompositeFunctionWrapper : KoCompositeOpGenericFunctorBase<typename Traits::channels_type>
{
    using channels_type = typename Traits::channels_type;

    static inline channels_type composeChannel(channels_type src, channels_type dst) {
        return compositeFunc(src, dst);
    }
};

template <class Traits,
          void compositeFunc(float, float, float, float&, float&, float&)>
struct CompositeFunctionWrapperHSL : KoCompositeOpGenericFunctorBase<typename Traits::channels_type>
{
    using channels_type = typename Traits::channels_type;

    static inline void composeChannels(float sr, float sg, float sb, float &dr, float &dg, float &db) {
        return compositeFunc(sr, sg, sb, dr, dg, db);
    }
};

template<typename T>
struct SafeCalculationTypeT {
    using type = T;
};

#ifdef HAVE_OPENEXR

template<>
struct SafeCalculationTypeT<half> {
    using type = float;
};

#endif /* HAVE_OPENEXR */

/**
 * A special metatype that switches `half` type into `float` to make
 * pixel processing more precise. All other types are kept the same.
 *
 * TODO: consider moving it to KoColorSpaceMathsTraits; it will require
 *       porting other blend modes to use it as well
 */
template<typename T>
using SafeCalculationType = typename SafeCalculationTypeT<T>::type;

}

/**
 * Generic CompositeOp for separable channel compositing functions
 *
 * A template to generate a KoCompositeOp class by just specifying a
 * blending/compositing function. This template works with compositing functions
 * for separable channels (means each channel of a pixel can be processed separately)
 */
template<
    class Traits,
    typename CompositeOpFunctor,
    typename BlendingPolicy
>
class KoCompositeOpGenericSCFunctor: public KoCompositeOpBase< Traits, KoCompositeOpGenericSCFunctor<Traits,CompositeOpFunctor,BlendingPolicy> >
{
    typedef KoCompositeOpBase< Traits, KoCompositeOpGenericSCFunctor<Traits,CompositeOpFunctor,BlendingPolicy> > base_class;
    typedef typename Traits::channels_type                                            channels_type;
    
    static const qint32 channels_nb = Traits::channels_nb;
    static const qint32 alpha_pos   = Traits::alpha_pos;
    
public:
    KoCompositeOpGenericSCFunctor(const KoColorSpace* cs, const QString& id, const QString& category)
        : base_class(cs, id, category) { }

public:
    template<bool alphaLocked, bool allChannelFlags>
    inline static channels_type composeColorChannels(const channels_type* src, channels_type srcAlpha,
                                                     channels_type*       dst, channels_type dstAlpha, channels_type maskAlpha,
                                                     channels_type opacity, const QBitArray& channelFlags) {
        using namespace Arithmetic;

        srcAlpha = mul(srcAlpha, maskAlpha, opacity);

        /**
         * F16 spaces have very low precision near zero and unit values.
         * I.e. if we try to multiply some random number by 1.0/255.0 and
         * then divide by this same value, most probably we get a huge error.
         *
         * HALF_NRM_MIN is ~0.00006, which means that any value below 0.0153
         * (3.9 in 0...255 range) cannot pass a round-trip test for
         * premultiplication operation, when alpha channel is 1.0/255.0.
         *
         * That is why we process F16 spaces directly in F32 space to lift the
         * precision and avoid numerical instabilities.
         */
        using safe_calculation_type = detail::SafeCalculationType<channels_type>;

        safe_calculation_type srcAlphaSafe = srcAlpha;
        safe_calculation_type dstAlphaSafe = dstAlpha;

        if (isZeroValueFuzzy(srcAlphaSafe)) {
            return dstAlpha;
        }

        if(alphaLocked) {
            if(!isZeroValueFuzzy(dstAlphaSafe)) {
                for(qint32 i=0; i <channels_nb; i++) {
                    if(i != alpha_pos && (allChannelFlags || channelFlags.testBit(i))) {
                        const safe_calculation_type srcInBlendSpace =
                                CompositeOpFunctor::clampSourceChannelValue(
                                    BlendingPolicy::toAdditiveSpace(
                                        src[i]));
                        const safe_calculation_type dstInBlendSpace =
                                CompositeOpFunctor::clampDestinationChannelValue(
                                    BlendingPolicy::toAdditiveSpace(
                                        dst[i]));

                        dst[i] = BlendingPolicy::fromAdditiveSpace(
                            lerp(dstInBlendSpace,
                                 safe_calculation_type(CompositeOpFunctor::composeChannel(srcInBlendSpace, dstInBlendSpace)),
                                 srcAlphaSafe));
                    }
                }
            }

            return dstAlpha;
        } else if (isZeroValueFuzzy(dstAlphaSafe)) {
            for(qint32 i=0; i <channels_nb; i++) {
                if(i != alpha_pos && (allChannelFlags || channelFlags.testBit(i))) {
                    dst[i] = BlendingPolicy::fromAdditiveSpace(
                                CompositeOpFunctor::clampSourceChannelValue(
                                    BlendingPolicy::toAdditiveSpace(src[i])));
                }
            }
            return srcAlpha;
        } else if (isUnitValueFuzzy(dstAlphaSafe)) {
            for(qint32 i=0; i <channels_nb; i++) {
                if(i != alpha_pos && (allChannelFlags || channelFlags.testBit(i))) {
                    const safe_calculation_type srcInBlendSpace =
                            CompositeOpFunctor::clampSourceChannelValue(
                                BlendingPolicy::toAdditiveSpace(
                                    src[i]));
                    const safe_calculation_type dstInBlendSpace =
                            CompositeOpFunctor::clampDestinationChannelValue(
                                BlendingPolicy::toAdditiveSpace(
                                    dst[i]));

                    dst[i] = BlendingPolicy::fromAdditiveSpace(
                        lerp(dstInBlendSpace,
                             safe_calculation_type(CompositeOpFunctor::composeChannel(srcInBlendSpace, dstInBlendSpace)),
                             srcAlphaSafe));
                }
            }
            return unitValue<channels_type>();
        }  else if (isUnitValueFuzzy(srcAlphaSafe)) {
            for(qint32 i=0; i <channels_nb; i++) {
                if(i != alpha_pos && (allChannelFlags || channelFlags.testBit(i))) {
                    const safe_calculation_type srcInBlendSpace =
                            CompositeOpFunctor::clampSourceChannelValue(
                                BlendingPolicy::toAdditiveSpace(
                                    src[i]));
                    const safe_calculation_type dstInBlendSpace =
                            CompositeOpFunctor::clampDestinationChannelValue(
                                BlendingPolicy::toAdditiveSpace(
                                    dst[i]));

                    dst[i] = BlendingPolicy::fromAdditiveSpace(
                        lerp(srcInBlendSpace,
                             safe_calculation_type(CompositeOpFunctor::composeChannel(srcInBlendSpace, dstInBlendSpace)),
                             dstAlphaSafe));
                }
            }
            return unitValue<channels_type>();
        } else {
            safe_calculation_type newDstAlpha = unionShapeOpacity(srcAlphaSafe, dstAlphaSafe);

            if (!isZeroValueFuzzy(newDstAlpha)) {

                for(qint32 i=0; i <channels_nb; i++) {
                    if(i != alpha_pos && (allChannelFlags || channelFlags.testBit(i))) {
                        const safe_calculation_type srcInBlendSpace =
                                CompositeOpFunctor::clampSourceChannelValue(
                                    BlendingPolicy::toAdditiveSpace(
                                        src[i]));
                        const safe_calculation_type dstInBlendSpace =
                                CompositeOpFunctor::clampDestinationChannelValue(
                                    BlendingPolicy::toAdditiveSpace(
                                        dst[i]));

                        safe_calculation_type result =
                            blend(srcInBlendSpace, srcAlphaSafe,
                                  dstInBlendSpace, dstAlphaSafe,
                                  safe_calculation_type(CompositeOpFunctor::composeChannel(srcInBlendSpace, dstInBlendSpace)));

                        dst[i] = BlendingPolicy::fromAdditiveSpace(div(result, newDstAlpha));
                    }
                }
            }

            return newDstAlpha;
        }
    }
};

template<
    class Traits,
    typename Traits::channels_type compositeFunc(typename Traits::channels_type, typename Traits::channels_type),
    typename BlendingPolicy
>
class KoCompositeOpGenericSC : public KoCompositeOpGenericSCFunctor<Traits, detail::CompositeFunctionWrapper<Traits, compositeFunc>, BlendingPolicy>
{
protected:
    using base_class = KoCompositeOpGenericSCFunctor<Traits, detail::CompositeFunctionWrapper<Traits, compositeFunc>, BlendingPolicy>;
public:
    using base_class::base_class;
};

/**
 * Generic CompositeOp for nonseparable/HSL channel compositing functions
 * 
 * A template to generate a KoCompositeOp class by just specifying a
 * blending/compositing function. This template works with compositing functions
 * for RGB channels only (the channels can not be processed separately)
 */
template<class Traits, typename CompositeOpFunctor>
class KoCompositeOpGenericHSLFunctor: public KoCompositeOpBase< Traits, KoCompositeOpGenericHSLFunctor<Traits,CompositeOpFunctor> >
{
    typedef KoCompositeOpBase< Traits, KoCompositeOpGenericHSLFunctor<Traits,CompositeOpFunctor>> base_class;
    typedef typename Traits::channels_type channels_type;
    
    static const qint32 red_pos   = Traits::red_pos;
    static const qint32 green_pos = Traits::green_pos;
    static const qint32 blue_pos  = Traits::blue_pos;
    
public:
    KoCompositeOpGenericHSLFunctor(const KoColorSpace* cs, const QString& id, const QString& category)
        : base_class(cs, id, category) { }
    
public:
    template<bool alphaLocked, bool allChannelFlags>
    inline static channels_type composeColorChannels(const channels_type* src, channels_type srcAlpha,
                                                     channels_type*       dst, channels_type dstAlpha, channels_type maskAlpha,
                                                     channels_type opacity, const QBitArray& channelFlags) {
        using namespace Arithmetic;

        srcAlpha = mul(srcAlpha, maskAlpha, opacity);

        if(alphaLocked) {
            if(dstAlpha != zeroValue<channels_type>()) {
                float srcR = scale<float>(CompositeOpFunctor::clampSourceChannelValue(src[red_pos]));
                float srcG = scale<float>(CompositeOpFunctor::clampSourceChannelValue(src[green_pos]));
                float srcB = scale<float>(CompositeOpFunctor::clampSourceChannelValue(src[blue_pos]));

                float dstR = scale<float>(CompositeOpFunctor::clampDestinationChannelValue(dst[red_pos]));
                float dstG = scale<float>(CompositeOpFunctor::clampDestinationChannelValue(dst[green_pos]));
                float dstB = scale<float>(CompositeOpFunctor::clampDestinationChannelValue(dst[blue_pos]));

                CompositeOpFunctor::composeChannels(srcR, srcG, srcB, dstR, dstG, dstB);

                if(allChannelFlags || channelFlags.testBit(red_pos))
                    dst[red_pos] = lerp(dst[red_pos], scale<channels_type>(dstR), srcAlpha);

                if(allChannelFlags || channelFlags.testBit(green_pos))
                    dst[green_pos] = lerp(dst[green_pos], scale<channels_type>(dstG), srcAlpha);

                if(allChannelFlags || channelFlags.testBit(blue_pos))
                    dst[blue_pos] = lerp(dst[blue_pos], scale<channels_type>(dstB), srcAlpha);
            }

            return dstAlpha;
        }
        else {
            channels_type newDstAlpha = unionShapeOpacity(srcAlpha, dstAlpha);

            if(newDstAlpha != zeroValue<channels_type>()) {
                float srcR = scale<float>(CompositeOpFunctor::clampSourceChannelValue(src[red_pos]));
                float srcG = scale<float>(CompositeOpFunctor::clampSourceChannelValue(src[green_pos]));
                float srcB = scale<float>(CompositeOpFunctor::clampSourceChannelValue(src[blue_pos]));

                float dstR = scale<float>(CompositeOpFunctor::clampDestinationChannelValue(dst[red_pos]));
                float dstG = scale<float>(CompositeOpFunctor::clampDestinationChannelValue(dst[green_pos]));
                float dstB = scale<float>(CompositeOpFunctor::clampDestinationChannelValue(dst[blue_pos]));

                CompositeOpFunctor::composeChannels(srcR, srcG, srcB, dstR, dstG, dstB);

                if(allChannelFlags || channelFlags.testBit(red_pos))
                    dst[red_pos] = div(blend(src[red_pos], srcAlpha, dst[red_pos], dstAlpha, scale<channels_type>(dstR)), newDstAlpha);

                if(allChannelFlags || channelFlags.testBit(green_pos))
                    dst[green_pos] = div(blend(src[green_pos], srcAlpha, dst[green_pos], dstAlpha, scale<channels_type>(dstG)), newDstAlpha);

                if(allChannelFlags || channelFlags.testBit(blue_pos))
                    dst[blue_pos] = div(blend(src[blue_pos], srcAlpha, dst[blue_pos], dstAlpha, scale<channels_type>(dstB)), newDstAlpha);
            }

            return newDstAlpha;
        }
    }
};


template<class Traits, void compositeFunc(float, float, float, float&, float&, float&)>
class KoCompositeOpGenericHSL : public KoCompositeOpGenericHSLFunctor<Traits, detail::CompositeFunctionWrapperHSL<Traits, compositeFunc>>
{
protected:
    using base_class = KoCompositeOpGenericHSLFunctor<Traits, detail::CompositeFunctionWrapperHSL<Traits, compositeFunc>>;
public:
    using base_class::base_class;
};


/**
 * Generic CompositeOp for Paint Tool SAI blend modes.
 *
 * This is similar to KoCompositeOpGenericSC, but hands the composite function the source color in a premultiplied state
 * and also passes the source alpha along, which some of the composite functions make use of.
 *
 * The compositing logic comes from psd-export by cromachina, licensed under MIT:
 * https://github.com/cromachina/psd-export
 */
template<class Traits,
         typename Traits::channels_type compositeFunc(typename Traits::channels_type,
                                                      typename Traits::channels_type,
                                                      typename Traits::channels_type),
         typename BlendingPolicy>
class KoCompositeOpGenericSCSAI
    : public KoCompositeOpBase<Traits, KoCompositeOpGenericSCSAI<Traits, compositeFunc, BlendingPolicy>>
{
    typedef KoCompositeOpBase<Traits, KoCompositeOpGenericSCSAI<Traits, compositeFunc, BlendingPolicy>> base_class;
    typedef typename Traits::channels_type channels_type;

    static constexpr qint32 channels_nb = Traits::channels_nb;
    static constexpr qint32 alpha_pos = Traits::alpha_pos;

public:
    KoCompositeOpGenericSCSAI(const KoColorSpace *cs, const QString &id, const QString &category)
        : base_class(cs, id, category)
    {
    }

public:
    template<bool alphaLocked, bool allChannelFlags>
    inline static channels_type composeColorChannels(const channels_type *src,
                                                     channels_type srcAlpha,
                                                     channels_type *dst,
                                                     channels_type dstAlpha,
                                                     channels_type maskAlpha,
                                                     channels_type opacity,
                                                     const QBitArray &channelFlags)
    {
        using namespace Arithmetic;

        srcAlpha = mul(srcAlpha, maskAlpha, opacity);
        if (srcAlpha == zeroValue<channels_type>()) {
            return dstAlpha;
        }

        if constexpr (alphaLocked) {
            if (dstAlpha != zeroValue<channels_type>()) {
                for (qint32 i = 0; i < channels_nb; i++) {
                    if (i != alpha_pos && (allChannelFlags || channelFlags.testBit(i))) {
                        // SPDX-SnippetBegin
                        // SPDX-License-Identifier: MIT
                        // SPDX-SnippetName: SAI blending logic based on psd-export by cromachina
                        channels_type srcInBlendSpace = BlendingPolicy::toAdditiveSpace(src[i]);
                        if constexpr (!std::numeric_limits<channels_type>::is_integer) {
                            if (srcInBlendSpace < zeroValue<channels_type>()) {
                                srcInBlendSpace = zeroValue<channels_type>();
                            }
                        }
                        channels_type dstInBlendSpace = BlendingPolicy::toAdditiveSpace(dst[i]);
                        channels_type srcPremultiplied = mul(srcInBlendSpace, srcAlpha);
                        channels_type resultInBlendSpace = compositeFunc(srcPremultiplied, dstInBlendSpace, srcAlpha);
                        dst[i] = BlendingPolicy::fromAdditiveSpace(resultInBlendSpace);
                        // SPDX-SnippetEnd
                    }
                }
            }

            return dstAlpha;
        } else {
            channels_type newDstAlpha = unionShapeOpacity(srcAlpha, dstAlpha);

            if (newDstAlpha != zeroValue<channels_type>()) {
                for (qint32 i = 0; i < channels_nb; i++) {
                    if (i != alpha_pos && (allChannelFlags || channelFlags.testBit(i))) {
                        // SPDX-SnippetBegin
                        // SPDX-License-Identifier: MIT
                        // SPDX-SnippetName: SAI blending logic based on psd-export by cromachina
                        channels_type srcInBlendSpace = BlendingPolicy::toAdditiveSpace(src[i]);
                        if constexpr (!std::numeric_limits<channels_type>::is_integer) {
                            if (srcInBlendSpace < zeroValue<channels_type>()) {
                                srcInBlendSpace = zeroValue<channels_type>();
                            }
                        }
                        channels_type dstInBlendSpace = BlendingPolicy::toAdditiveSpace(dst[i]);
                        channels_type srcPremultiplied = mul(srcInBlendSpace, srcAlpha);
                        channels_type resultPremultiplied =
                            lerp(srcPremultiplied,
                                 compositeFunc(srcPremultiplied, dstInBlendSpace, srcAlpha),
                                 dstAlpha);
                        channels_type resultInBlendSpace = div(resultPremultiplied, newDstAlpha);
                        dst[i] = BlendingPolicy::fromAdditiveSpace(resultInBlendSpace);
                        // SPDX-SnippetEnd
                    }
                }
            }

            return newDstAlpha;
        }
    }
};



#endif // _KOCOMPOSITEOP_GENERIC_H_
