/*
  ==============================================================================

   This file is part of the JUCE framework.
   Copyright (c) Raw Material Software Limited

   JUCE is an open source framework subject to commercial or open source
   licensing.

   By downloading, installing, or using the JUCE framework, or combining the
   JUCE framework with any other source code, object code, content or any other
   copyrightable work, you agree to the terms of the JUCE End User Licence
   Agreement, and all incorporated terms including the JUCE Privacy Policy and
   the JUCE Website Terms of Service, as applicable, which will bind you. If you
   do not agree to the terms of these agreements, we will not license the JUCE
   framework to you, and you must discontinue the installation or download
   process and cease use of the JUCE framework.

   JUCE End User Licence Agreement: https://juce.com/legal/juce-9-licence/
   JUCE Privacy Policy: https://juce.com/juce-privacy-policy
   JUCE Website Terms of Service: https://juce.com/juce-website-terms-of-service/

   Or:

   You may also use this code under the terms of the AGPLv3:
   https://www.gnu.org/licenses/agpl-3.0.en.html

   THE JUCE FRAMEWORK IS PROVIDED "AS IS" WITHOUT ANY WARRANTY, AND ALL
   WARRANTIES, WHETHER EXPRESSED OR IMPLIED, INCLUDING WARRANTY OF
   MERCHANTABILITY OR FITNESS FOR A PARTICULAR PURPOSE, ARE DISCLAIMED.

  ==============================================================================
*/

#pragma once

#include <juce_audio_processors_headless/utilities/juce_FlagCache.h>

/** @cond */
namespace juce
{

JUCE_BEGIN_NO_SANITIZE ("vptr")

//==============================================================================
inline juce::String toString (const Steinberg::char8* string) noexcept       { return juce::String (juce::CharPointer_UTF8  ((juce::CharPointer_UTF8::CharType*)  string)); }
inline juce::String toString (const Steinberg::char16* string) noexcept      { return juce::String (juce::CharPointer_UTF16 ((juce::CharPointer_UTF16::CharType*) string)); }

// NB: The casts are handled by a Steinberg::UString operator
inline juce::String toString (const Steinberg::UString128& string) noexcept  { return toString (static_cast<const Steinberg::char16*> (string)); }
inline juce::String toString (const Steinberg::UString256& string) noexcept  { return toString (static_cast<const Steinberg::char16*> (string)); }

inline Steinberg::Vst::TChar* toString (const juce::String& source) noexcept { return reinterpret_cast<Steinberg::Vst::TChar*> (source.toUTF16().getAddress()); }

inline void toString128 (Steinberg::Vst::String128 result, const char* source)
{
    Steinberg::UString (result, 128).fromAscii (source);
}

inline void toString128 (Steinberg::Vst::String128 result, const juce::String& source)
{
    Steinberg::UString (result, 128).assign (toString (source));
}

//==============================================================================
#if VST_VERSION < 0x030608
 #define kAmbi1stOrderACN kBFormat
#endif

#if JUCE_WINDOWS
 static const Steinberg::FIDString defaultVST3WindowType = Steinberg::kPlatformTypeHWND;
#elif JUCE_MAC
 static const Steinberg::FIDString defaultVST3WindowType = Steinberg::kPlatformTypeNSView;
#elif JUCE_LINUX || JUCE_BSD
 static const Steinberg::FIDString defaultVST3WindowType = Steinberg::kPlatformTypeX11EmbedWindowID;
#endif

//==============================================================================
static inline Steinberg::Vst::SpeakerArrangement getArrangementForBus (Steinberg::Vst::IAudioProcessor* processor,
                                                                       bool isInput, int busIndex)
{
    Steinberg::Vst::SpeakerArrangement arrangement = Steinberg::Vst::SpeakerArr::kEmpty;

    if (processor != nullptr)
        processor->getBusArrangement (isInput ? Steinberg::Vst::kInput : Steinberg::Vst::kOutput,
                                      (Steinberg::int32) busIndex, arrangement);

    return arrangement;
}

static std::optional<Steinberg::Vst::Speaker> getSpeakerType (const AudioChannelSet& set, AudioChannelSet::ChannelType type) noexcept
{
    switch (type)
    {
        case AudioChannelSet::left:              return Steinberg::Vst::kSpeakerL;
        case AudioChannelSet::right:             return Steinberg::Vst::kSpeakerR;
        case AudioChannelSet::centre:            return (set == AudioChannelSet::mono() ? Steinberg::Vst::kSpeakerM : Steinberg::Vst::kSpeakerC);

        case AudioChannelSet::LFE:               return Steinberg::Vst::kSpeakerLfe;
        case AudioChannelSet::leftSurround:      return Steinberg::Vst::kSpeakerLs;
        case AudioChannelSet::rightSurround:     return Steinberg::Vst::kSpeakerRs;
        case AudioChannelSet::leftCentre:        return Steinberg::Vst::kSpeakerLc;
        case AudioChannelSet::rightCentre:       return Steinberg::Vst::kSpeakerRc;
        case AudioChannelSet::centreSurround:    return Steinberg::Vst::kSpeakerCs;
        case AudioChannelSet::leftSurroundSide:  return Steinberg::Vst::kSpeakerSl;
        case AudioChannelSet::rightSurroundSide: return Steinberg::Vst::kSpeakerSr;
        case AudioChannelSet::topMiddle:         return Steinberg::Vst::kSpeakerTc; /* kSpeakerTm */
        case AudioChannelSet::topFrontLeft:      return Steinberg::Vst::kSpeakerTfl;
        case AudioChannelSet::topFrontCentre:    return Steinberg::Vst::kSpeakerTfc;
        case AudioChannelSet::topFrontRight:     return Steinberg::Vst::kSpeakerTfr;
        case AudioChannelSet::topRearLeft:       return Steinberg::Vst::kSpeakerTrl;
        case AudioChannelSet::topRearCentre:     return Steinberg::Vst::kSpeakerTrc;
        case AudioChannelSet::topRearRight:      return Steinberg::Vst::kSpeakerTrr;
        case AudioChannelSet::LFE2:              return Steinberg::Vst::kSpeakerLfe2;
        case AudioChannelSet::leftSurroundRear:  return Steinberg::Vst::kSpeakerLcs;
        case AudioChannelSet::rightSurroundRear: return Steinberg::Vst::kSpeakerRcs;
        case AudioChannelSet::proximityLeft:     return Steinberg::Vst::kSpeakerPl;
        case AudioChannelSet::proximityRight:    return Steinberg::Vst::kSpeakerPr;
        case AudioChannelSet::ambisonicACN0:     return Steinberg::Vst::kSpeakerACN0;
        case AudioChannelSet::ambisonicACN1:     return Steinberg::Vst::kSpeakerACN1;
        case AudioChannelSet::ambisonicACN2:     return Steinberg::Vst::kSpeakerACN2;
        case AudioChannelSet::ambisonicACN3:     return Steinberg::Vst::kSpeakerACN3;
        case AudioChannelSet::ambisonicACN4:     return Steinberg::Vst::kSpeakerACN4;
        case AudioChannelSet::ambisonicACN5:     return Steinberg::Vst::kSpeakerACN5;
        case AudioChannelSet::ambisonicACN6:     return Steinberg::Vst::kSpeakerACN6;
        case AudioChannelSet::ambisonicACN7:     return Steinberg::Vst::kSpeakerACN7;
        case AudioChannelSet::ambisonicACN8:     return Steinberg::Vst::kSpeakerACN8;
        case AudioChannelSet::ambisonicACN9:     return Steinberg::Vst::kSpeakerACN9;
        case AudioChannelSet::ambisonicACN10:    return Steinberg::Vst::kSpeakerACN10;
        case AudioChannelSet::ambisonicACN11:    return Steinberg::Vst::kSpeakerACN11;
        case AudioChannelSet::ambisonicACN12:    return Steinberg::Vst::kSpeakerACN12;
        case AudioChannelSet::ambisonicACN13:    return Steinberg::Vst::kSpeakerACN13;
        case AudioChannelSet::ambisonicACN14:    return Steinberg::Vst::kSpeakerACN14;
        case AudioChannelSet::ambisonicACN15:    return Steinberg::Vst::kSpeakerACN15;
        case AudioChannelSet::ambisonicACN16:    return Steinberg::Vst::kSpeakerACN16;
        case AudioChannelSet::ambisonicACN17:    return Steinberg::Vst::kSpeakerACN17;
        case AudioChannelSet::ambisonicACN18:    return Steinberg::Vst::kSpeakerACN18;
        case AudioChannelSet::ambisonicACN19:    return Steinberg::Vst::kSpeakerACN19;
        case AudioChannelSet::ambisonicACN20:    return Steinberg::Vst::kSpeakerACN20;
        case AudioChannelSet::ambisonicACN21:    return Steinberg::Vst::kSpeakerACN21;
        case AudioChannelSet::ambisonicACN22:    return Steinberg::Vst::kSpeakerACN22;
        case AudioChannelSet::ambisonicACN23:    return Steinberg::Vst::kSpeakerACN23;
        case AudioChannelSet::ambisonicACN24:    return Steinberg::Vst::kSpeakerACN24;
        case AudioChannelSet::topSideLeft:       return Steinberg::Vst::kSpeakerTsl;
        case AudioChannelSet::topSideRight:      return Steinberg::Vst::kSpeakerTsr;
        case AudioChannelSet::bottomFrontLeft:   return Steinberg::Vst::kSpeakerBfl;
        case AudioChannelSet::bottomFrontCentre: return Steinberg::Vst::kSpeakerBfc;
        case AudioChannelSet::bottomFrontRight:  return Steinberg::Vst::kSpeakerBfr;
        case AudioChannelSet::bottomSideLeft:    return Steinberg::Vst::kSpeakerBsl;
        case AudioChannelSet::bottomSideRight:   return Steinberg::Vst::kSpeakerBsr;
        case AudioChannelSet::bottomRearLeft:    return Steinberg::Vst::kSpeakerBrl;
        case AudioChannelSet::bottomRearCentre:  return Steinberg::Vst::kSpeakerBrc;
        case AudioChannelSet::bottomRearRight:   return Steinberg::Vst::kSpeakerBrr;
        case AudioChannelSet::wideLeft:          return Steinberg::Vst::kSpeakerLw;
        case AudioChannelSet::wideRight:         return Steinberg::Vst::kSpeakerRw;

        case AudioChannelSet::discreteChannel0:  return Steinberg::Vst::kSpeakerM;

        case AudioChannelSet::ambisonicACN25:
        case AudioChannelSet::ambisonicACN26:
        case AudioChannelSet::ambisonicACN27:
        case AudioChannelSet::ambisonicACN28:
        case AudioChannelSet::ambisonicACN29:
        case AudioChannelSet::ambisonicACN30:
        case AudioChannelSet::ambisonicACN31:
        case AudioChannelSet::ambisonicACN32:
        case AudioChannelSet::ambisonicACN33:
        case AudioChannelSet::ambisonicACN34:
        case AudioChannelSet::ambisonicACN35:
        case AudioChannelSet::ambisonicACN36:
        case AudioChannelSet::ambisonicACN37:
        case AudioChannelSet::ambisonicACN38:
        case AudioChannelSet::ambisonicACN39:
        case AudioChannelSet::ambisonicACN40:
        case AudioChannelSet::ambisonicACN41:
        case AudioChannelSet::ambisonicACN42:
        case AudioChannelSet::ambisonicACN43:
        case AudioChannelSet::ambisonicACN44:
        case AudioChannelSet::ambisonicACN45:
        case AudioChannelSet::ambisonicACN46:
        case AudioChannelSet::ambisonicACN47:
        case AudioChannelSet::ambisonicACN48:
        case AudioChannelSet::ambisonicACN49:
        case AudioChannelSet::ambisonicACN50:
        case AudioChannelSet::ambisonicACN51:
        case AudioChannelSet::ambisonicACN52:
        case AudioChannelSet::ambisonicACN53:
        case AudioChannelSet::ambisonicACN54:
        case AudioChannelSet::ambisonicACN55:
        case AudioChannelSet::ambisonicACN56:
        case AudioChannelSet::ambisonicACN57:
        case AudioChannelSet::ambisonicACN58:
        case AudioChannelSet::ambisonicACN59:
        case AudioChannelSet::ambisonicACN60:
        case AudioChannelSet::ambisonicACN61:
        case AudioChannelSet::ambisonicACN62:
        case AudioChannelSet::ambisonicACN63:
        case AudioChannelSet::unknown:
            break;
    }

    return {};
}

static std::optional<AudioChannelSet::ChannelType> getChannelType (Steinberg::Vst::SpeakerArrangement arr, Steinberg::Vst::Speaker type) noexcept
{
    switch (type)
    {
        case Steinberg::Vst::kSpeakerL:     return AudioChannelSet::left;
        case Steinberg::Vst::kSpeakerR:     return AudioChannelSet::right;
        case Steinberg::Vst::kSpeakerC:     return AudioChannelSet::centre;
        case Steinberg::Vst::kSpeakerLfe:   return AudioChannelSet::LFE;
        case Steinberg::Vst::kSpeakerLs:    return AudioChannelSet::leftSurround;
        case Steinberg::Vst::kSpeakerRs:    return AudioChannelSet::rightSurround;
        case Steinberg::Vst::kSpeakerLc:    return AudioChannelSet::leftCentre;
        case Steinberg::Vst::kSpeakerRc:    return AudioChannelSet::rightCentre;
        case Steinberg::Vst::kSpeakerCs:    return AudioChannelSet::centreSurround;
        case Steinberg::Vst::kSpeakerSl:    return AudioChannelSet::leftSurroundSide;
        case Steinberg::Vst::kSpeakerSr:    return AudioChannelSet::rightSurroundSide;
        case Steinberg::Vst::kSpeakerTc:    return AudioChannelSet::topMiddle;  /* kSpeakerTm */
        case Steinberg::Vst::kSpeakerTfl:   return AudioChannelSet::topFrontLeft;
        case Steinberg::Vst::kSpeakerTfc:   return AudioChannelSet::topFrontCentre;
        case Steinberg::Vst::kSpeakerTfr:   return AudioChannelSet::topFrontRight;
        case Steinberg::Vst::kSpeakerTrl:   return AudioChannelSet::topRearLeft;
        case Steinberg::Vst::kSpeakerTrc:   return AudioChannelSet::topRearCentre;
        case Steinberg::Vst::kSpeakerTrr:   return AudioChannelSet::topRearRight;
        case Steinberg::Vst::kSpeakerLfe2:  return AudioChannelSet::LFE2;
        case Steinberg::Vst::kSpeakerM:     return ((arr & Steinberg::Vst::kSpeakerC) != 0 ? AudioChannelSet::discreteChannel0 : AudioChannelSet::centre);
        case Steinberg::Vst::kSpeakerACN0:  return AudioChannelSet::ambisonicACN0;
        case Steinberg::Vst::kSpeakerACN1:  return AudioChannelSet::ambisonicACN1;
        case Steinberg::Vst::kSpeakerACN2:  return AudioChannelSet::ambisonicACN2;
        case Steinberg::Vst::kSpeakerACN3:  return AudioChannelSet::ambisonicACN3;
        case Steinberg::Vst::kSpeakerACN4:  return AudioChannelSet::ambisonicACN4;
        case Steinberg::Vst::kSpeakerACN5:  return AudioChannelSet::ambisonicACN5;
        case Steinberg::Vst::kSpeakerACN6:  return AudioChannelSet::ambisonicACN6;
        case Steinberg::Vst::kSpeakerACN7:  return AudioChannelSet::ambisonicACN7;
        case Steinberg::Vst::kSpeakerACN8:  return AudioChannelSet::ambisonicACN8;
        case Steinberg::Vst::kSpeakerACN9:  return AudioChannelSet::ambisonicACN9;
        case Steinberg::Vst::kSpeakerACN10: return AudioChannelSet::ambisonicACN10;
        case Steinberg::Vst::kSpeakerACN11: return AudioChannelSet::ambisonicACN11;
        case Steinberg::Vst::kSpeakerACN12: return AudioChannelSet::ambisonicACN12;
        case Steinberg::Vst::kSpeakerACN13: return AudioChannelSet::ambisonicACN13;
        case Steinberg::Vst::kSpeakerACN14: return AudioChannelSet::ambisonicACN14;
        case Steinberg::Vst::kSpeakerACN15: return AudioChannelSet::ambisonicACN15;
        case Steinberg::Vst::kSpeakerACN16: return AudioChannelSet::ambisonicACN16;
        case Steinberg::Vst::kSpeakerACN17: return AudioChannelSet::ambisonicACN17;
        case Steinberg::Vst::kSpeakerACN18: return AudioChannelSet::ambisonicACN18;
        case Steinberg::Vst::kSpeakerACN19: return AudioChannelSet::ambisonicACN19;
        case Steinberg::Vst::kSpeakerACN20: return AudioChannelSet::ambisonicACN20;
        case Steinberg::Vst::kSpeakerACN21: return AudioChannelSet::ambisonicACN21;
        case Steinberg::Vst::kSpeakerACN22: return AudioChannelSet::ambisonicACN22;
        case Steinberg::Vst::kSpeakerACN23: return AudioChannelSet::ambisonicACN23;
        case Steinberg::Vst::kSpeakerACN24: return AudioChannelSet::ambisonicACN24;
        case Steinberg::Vst::kSpeakerTsl:   return AudioChannelSet::topSideLeft;
        case Steinberg::Vst::kSpeakerTsr:   return AudioChannelSet::topSideRight;
        case Steinberg::Vst::kSpeakerLcs:   return AudioChannelSet::leftSurroundRear;
        case Steinberg::Vst::kSpeakerRcs:   return AudioChannelSet::rightSurroundRear;
        case Steinberg::Vst::kSpeakerBfl:   return AudioChannelSet::bottomFrontLeft;
        case Steinberg::Vst::kSpeakerBfc:   return AudioChannelSet::bottomFrontCentre;
        case Steinberg::Vst::kSpeakerBfr:   return AudioChannelSet::bottomFrontRight;
        case Steinberg::Vst::kSpeakerPl:    return AudioChannelSet::proximityLeft;
        case Steinberg::Vst::kSpeakerPr:    return AudioChannelSet::proximityRight;
        case Steinberg::Vst::kSpeakerBsl:   return AudioChannelSet::bottomSideLeft;
        case Steinberg::Vst::kSpeakerBsr:   return AudioChannelSet::bottomSideRight;
        case Steinberg::Vst::kSpeakerBrl:   return AudioChannelSet::bottomRearLeft;
        case Steinberg::Vst::kSpeakerBrc:   return AudioChannelSet::bottomRearCentre;
        case Steinberg::Vst::kSpeakerBrr:   return AudioChannelSet::bottomRearRight;
        case Steinberg::Vst::kSpeakerLw:    return AudioChannelSet::wideLeft;
        case Steinberg::Vst::kSpeakerRw:    return AudioChannelSet::wideRight;
    }

    return {};
}

namespace detail
{
    struct LayoutPair
    {
        Steinberg::Vst::SpeakerArrangement arrangement;
        std::initializer_list<AudioChannelSet::ChannelType> channelOrder;
    };

    using namespace Steinberg::Vst::SpeakerArr;
    using X = AudioChannelSet;

    /*  Maps VST3 layouts to the equivalent JUCE channels, in VST3 order.

        The channel types are taken from the equivalent JUCE AudioChannelSet, and then reordered to
        match the VST3 speaker positions.
    */
    const LayoutPair layoutTable[]
    {
        { kEmpty,                       {} },
        { kMono,                        { X::centre } },
        { kStereo,                      { X::left, X::right } },
        { k30Cine,                      { X::left, X::right, X::centre } },
        { k30Music,                     { X::left, X::right, X::surround } },
        { k40Cine,                      { X::left, X::right, X::centre, X::surround } },
        { k50,                          { X::left, X::right, X::centre, X::leftSurround, X::rightSurround } },
        { k51,                          { X::left, X::right, X::centre, X::LFE, X::leftSurround, X::rightSurround } },
        { k60Cine,                      { X::left, X::right, X::centre, X::leftSurround, X::rightSurround, X::centreSurround } },
        { k61Cine,                      { X::left, X::right, X::centre, X::LFE, X::leftSurround, X::rightSurround, X::centreSurround } },
        { k60Music,                     { X::left, X::right, X::leftSurround, X::rightSurround, X::leftSurroundSide, X::rightSurroundSide } },
        { k61Music,                     { X::left, X::right, X::LFE, X::leftSurround, X::rightSurround, X::leftSurroundSide, X::rightSurroundSide } },
        { k70Music,                     { X::left, X::right, X::centre, X::leftSurroundRear, X::rightSurroundRear, X::leftSurroundSide, X::rightSurroundSide } },
        { k70Cine,                      { X::left, X::right, X::centre, X::leftSurround, X::rightSurround, X::leftCentre, X::rightCentre } },
        { k71Music,                     { X::left, X::right, X::centre, X::LFE, X::leftSurroundRear, X::rightSurroundRear, X::leftSurroundSide, X::rightSurroundSide } },
        { k71Cine,                      { X::left, X::right, X::centre, X::LFE, X::leftSurround, X::rightSurround, X::leftCentre, X::rightCentre } },
        { k40Music,                     { X::left, X::right, X::leftSurround, X::rightSurround } },

        { k51_4,                        { X::left, X::right, X::centre, X::LFE, X::leftSurround, X::rightSurround, X::topFrontLeft, X::topFrontRight, X::topRearLeft, X::topRearRight } },
        { k50_4,                        { X::left, X::right, X::centre,         X::leftSurround, X::rightSurround, X::topFrontLeft, X::topFrontRight, X::topRearLeft, X::topRearRight } },
        { k71_2,                        { X::left, X::right, X::centre, X::LFE, X::leftSurroundRear, X::rightSurroundRear, X::leftSurroundSide, X::rightSurroundSide, X::topSideLeft, X::topSideRight } },
        { k70_2,                        { X::left, X::right, X::centre,         X::leftSurroundRear, X::rightSurroundRear, X::leftSurroundSide, X::rightSurroundSide, X::topSideLeft, X::topSideRight } },
        { k71_4,                        { X::left, X::right, X::centre, X::LFE, X::leftSurroundRear, X::rightSurroundRear, X::leftSurroundSide, X::rightSurroundSide, X::topFrontLeft, X::topFrontRight, X::topRearLeft, X::topRearRight } },
        { k70_4,                        { X::left, X::right, X::centre,         X::leftSurroundRear, X::rightSurroundRear, X::leftSurroundSide, X::rightSurroundSide, X::topFrontLeft, X::topFrontRight, X::topRearLeft, X::topRearRight } },
        { k71_6,                        { X::left, X::right, X::centre, X::LFE, X::leftSurroundRear, X::rightSurroundRear, X::leftSurroundSide, X::rightSurroundSide, X::topFrontLeft, X::topFrontRight, X::topRearLeft, X::topRearRight, X::topSideLeft, X::topSideRight } },
        { k70_6,                        { X::left, X::right, X::centre,         X::leftSurroundRear, X::rightSurroundRear, X::leftSurroundSide, X::rightSurroundSide, X::topFrontLeft, X::topFrontRight, X::topRearLeft, X::topRearRight, X::topSideLeft, X::topSideRight } },

        { k90_4_W,                      { X::left, X::right, X::centre,         X::leftSurroundRear, X::rightSurroundRear, X::leftSurroundSide, X::rightSurroundSide, X::topFrontLeft, X::topFrontRight, X::topRearLeft, X::topRearRight, X::wideLeft, X::wideRight } },
        { k91_4_W,                      { X::left, X::right, X::centre, X::LFE, X::leftSurroundRear, X::rightSurroundRear, X::leftSurroundSide, X::rightSurroundSide, X::topFrontLeft, X::topFrontRight, X::topRearLeft, X::topRearRight, X::wideLeft, X::wideRight } },
        { k90_6_W,                      { X::left, X::right, X::centre,         X::leftSurroundRear, X::rightSurroundRear, X::leftSurroundSide, X::rightSurroundSide, X::topFrontLeft, X::topFrontRight, X::topRearLeft, X::topRearRight, X::topSideLeft, X::topSideRight, X::wideLeft, X::wideRight } },
        { k91_6_W,                      { X::left, X::right, X::centre, X::LFE, X::leftSurroundRear, X::rightSurroundRear, X::leftSurroundSide, X::rightSurroundSide, X::topFrontLeft, X::topFrontRight, X::topRearLeft, X::topRearRight, X::topSideLeft, X::topSideRight, X::wideLeft, X::wideRight } },

        { k90_4,                        { X::left, X::right, X::centre,         X::leftSurround, X::rightSurround, X::leftCentre, X::rightCentre, X::leftSurroundSide, X::rightSurroundSide, X::topFrontLeft, X::topFrontRight, X::topRearLeft, X::topRearRight } },
        { k91_4,                        { X::left, X::right, X::centre, X::LFE, X::leftSurround, X::rightSurround, X::leftCentre, X::rightCentre, X::leftSurroundSide, X::rightSurroundSide, X::topFrontLeft, X::topFrontRight, X::topRearLeft, X::topRearRight } },
        { k90_6,                        { X::left, X::right, X::centre,         X::leftSurround, X::rightSurround, X::leftCentre, X::rightCentre, X::leftSurroundSide, X::rightSurroundSide, X::topFrontLeft, X::topFrontRight, X::topRearLeft, X::topRearRight, X::topSideLeft, X::topSideRight } },
        { k91_6,                        { X::left, X::right, X::centre, X::LFE, X::leftSurround, X::rightSurround, X::leftCentre, X::rightCentre, X::leftSurroundSide, X::rightSurroundSide, X::topFrontLeft, X::topFrontRight, X::topRearLeft, X::topRearRight, X::topSideLeft, X::topSideRight } },
    };

   #if JUCE_DEBUG
    static std::once_flag layoutTableCheckedFlag;
   #endif
}

inline bool isLayoutTableValid()
{
    for (const auto& item : detail::layoutTable)
        if ((size_t) countNumberOfBits ((uint64) item.arrangement) != item.channelOrder.size())
            return false;

    std::set<Steinberg::Vst::SpeakerArrangement> arrangements;

    for (const auto& item : detail::layoutTable)
        arrangements.insert (item.arrangement);

    if (arrangements.size() != (size_t) numElementsInArray (detail::layoutTable))
        return false; // There's a duplicate speaker arrangement

    return std::all_of (std::begin (detail::layoutTable), std::end (detail::layoutTable), [] (const auto& item)
    {
        return std::set<AudioChannelSet::ChannelType> (item.channelOrder).size() == item.channelOrder.size();
    });
}

static std::optional<Array<AudioChannelSet::ChannelType>> getSpeakerOrder (Steinberg::Vst::SpeakerArrangement arr)
{
    using namespace Steinberg::Vst;
    using namespace Steinberg::Vst::SpeakerArr;

   #if JUCE_DEBUG
    std::call_once (detail::layoutTableCheckedFlag, [] { jassert (isLayoutTableValid()); });
   #endif

    // Check if this is a layout with a hard-coded conversion
    const auto arrangementMatches = [arr] (const auto& layoutPair) { return layoutPair.arrangement == arr; };
    const auto iter = std::find_if (std::begin (detail::layoutTable), std::end (detail::layoutTable), arrangementMatches);

    if (iter != std::end (detail::layoutTable))
        return iter->channelOrder;

    // There's no hard-coded conversion, so assume that the channels are in the same orders in both layouts.
    const auto channels = getChannelCount (arr);
    Array<AudioChannelSet::ChannelType> result;
    result.ensureStorageAllocated (channels);

    for (auto i = 0; i < channels; ++i)
        if (const auto t = getChannelType (arr, getSpeaker (arr, i)))
            result.add (*t);

    if (getChannelCount (arr) == result.size())
        return result;

    return {};
}

struct Ambisonics
{
    struct Mapping
    {
        Steinberg::Vst::SpeakerArrangement arrangement;
        AudioChannelSet channelSet;
    };

    inline static const Mapping mappings[]
    {
        { Steinberg::Vst::SpeakerArr::kAmbi5thOrderACN, AudioChannelSet::ambisonic (5) },
        { Steinberg::Vst::SpeakerArr::kAmbi6thOrderACN, AudioChannelSet::ambisonic (6) },
        { Steinberg::Vst::SpeakerArr::kAmbi7thOrderACN, AudioChannelSet::ambisonic (7) },
    };

    Ambisonics() = delete;
};

static std::optional<Steinberg::Vst::SpeakerArrangement> getVst3SpeakerArrangement (const AudioChannelSet& channels) noexcept
{
    using namespace Steinberg::Vst::SpeakerArr;

   #if JUCE_DEBUG
    std::call_once (detail::layoutTableCheckedFlag, [] { jassert (isLayoutTableValid()); });
   #endif

    for (const auto& mapping : Ambisonics::mappings)
        if (channels == mapping.channelSet)
            return mapping.arrangement;

    const auto channelSetMatches = [&channels] (const auto& layoutPair)
    {
        return AudioChannelSet::channelSetWithChannels (layoutPair.channelOrder) == channels;
    };
    const auto iter = std::find_if (std::begin (detail::layoutTable), std::end (detail::layoutTable), channelSetMatches);

    if (iter != std::end (detail::layoutTable))
        return iter->arrangement;

    Steinberg::Vst::SpeakerArrangement result = 0;

    for (const auto& type : channels.getChannelTypes())
        if (const auto t = getSpeakerType (channels, type))
            result |= *t;

    if (getChannelCount (result) == channels.size())
        return result;

    return {};
}

inline std::optional<AudioChannelSet> getChannelSetForSpeakerArrangement (Steinberg::Vst::SpeakerArrangement arr) noexcept
{
    using namespace Steinberg::Vst::SpeakerArr;

    for (const auto& mapping : Ambisonics::mappings)
        if (arr == mapping.arrangement)
            return mapping.channelSet;

    if (const auto order = getSpeakerOrder (arr))
        return AudioChannelSet::channelSetWithChannels (*order);

    // VST3 <-> JUCE layout conversion error: report this bug to the JUCE forum
    return {};
}

//==============================================================================
/*
    Provides fast remapping of the channels on a single bus, from VST3 order to JUCE order.

    For multi-bus plugins, you'll need several instances of this, one per bus.
*/
struct ChannelMapping
{
    ChannelMapping (const AudioChannelSet& layout, bool activeIn)
        : indices (makeChannelIndices (layout)), active (activeIn) {}

    explicit ChannelMapping (const AudioChannelSet& layout)
        : ChannelMapping (layout, true) {}

    explicit ChannelMapping (const AudioProcessor::Bus& bus)
        : ChannelMapping (bus.getLastEnabledLayout(), bus.isEnabled()) {}

    int getJuceChannelForVst3Channel (int vst3Channel) const { return indices[(size_t) vst3Channel]; }

    size_t size() const { return indices.size(); }

    void setActive (bool x) { active = x; }
    bool isActive() const { return active; }

private:
    /*  Builds a table that provides the index of the corresponding JUCE channel, given a VST3 channel.

        Depending on the mapping, the VST3 arrangement and JUCE arrangement may not contain channels
        that map 1:1 via getChannelType. For example, the VST3 7.1 layout contains
        'kSpeakerLs' which maps to the 'leftSurround' channel type, but the JUCE 7.1 layout does not
        contain this channel type. As a result, we need to try to map the channels sensibly, even
        if there's not a 'direct' mapping.
    */
    static std::vector<int> makeChannelIndices (const AudioChannelSet& juceArrangement)
    {
        const auto order = [&]
        {
            const auto fallback = juceArrangement.getChannelTypes();
            const auto vst3Arrangement = getVst3SpeakerArrangement (juceArrangement);

            if (! vst3Arrangement.has_value())
                return fallback;

            const auto reordered = getSpeakerOrder (*vst3Arrangement);

            if (! reordered.has_value() || AudioChannelSet::channelSetWithChannels (*reordered) != juceArrangement)
                return fallback;

            return *reordered;
        }();

        std::vector<int> result;

        for (const auto& type : order)
            result.push_back (juceArrangement.getChannelIndexForType (type));

        return result;
    }

    std::vector<int> indices;
    bool active = true;
};

class DynamicChannelMapping
{
public:
    DynamicChannelMapping (const AudioChannelSet& channelSet, bool active)
        : set (channelSet), map (channelSet, active) {}

    explicit DynamicChannelMapping (const AudioChannelSet& channelSet)
        : DynamicChannelMapping (channelSet, true) {}

    explicit DynamicChannelMapping (const AudioProcessor::Bus& bus)
        : DynamicChannelMapping (bus.getLastEnabledLayout(), bus.isEnabled()) {}

    AudioChannelSet getAudioChannelSet() const { return set; }
    int getJuceChannelForVst3Channel (int vst3Channel) const { return map.getJuceChannelForVst3Channel (vst3Channel); }
    size_t size() const { return map.size(); }

    /*  Returns true if the host has activated this bus. */
    bool isHostActive()   const { return hostActive; }
    /*  Returns true if the AudioProcessor expects this bus to be active. */
    bool isClientActive() const { return map.isActive(); }

    void setHostActive   (bool active)   { hostActive   = active; }
    void setClientActive (bool active)   { map.setActive (active); }

private:
    AudioChannelSet set;
    ChannelMapping map;
    bool hostActive = false;
};

//==============================================================================
inline auto& getAudioBusPointer (detail::Tag<float>,  Steinberg::Vst::AudioBusBuffers& data) { return data.channelBuffers32; }
inline auto& getAudioBusPointer (detail::Tag<double>, Steinberg::Vst::AudioBusBuffers& data) { return data.channelBuffers64; }

static inline int countUsedClientChannels (const std::vector<DynamicChannelMapping>& inputMap,
                                           const std::vector<DynamicChannelMapping>& outputMap)
{
    const auto countUsedChannelsInVector = [] (const std::vector<DynamicChannelMapping>& map)
    {
        return std::accumulate (map.begin(), map.end(), 0, [] (auto acc, const auto& item)
        {
            return acc + (item.isClientActive() ? (int) item.size() : 0);
        });
    };

    return jmax (countUsedChannelsInVector (inputMap), countUsedChannelsInVector (outputMap));
}

template <typename FloatType>
class ScratchBuffer
{
public:
    void setSize (int numChannels, int blockSize)
    {
        buffer.setSize (numChannels, blockSize);
    }

    void clear() { channelCounter = 0; }

    auto* getNextChannelBuffer() { return buffer.getWritePointer (channelCounter++); }

    auto getArrayOfWritePointers() { return buffer.getArrayOfWritePointers(); }

private:
    AudioBuffer<FloatType> buffer;
    int channelCounter = 0;
};

template <typename FloatType>
static int countValidBuses (Steinberg::Vst::AudioBusBuffers* buffers, int32 num)
{
    return (int) std::distance (buffers, std::find_if (buffers, buffers + num, [] (auto& buf)
    {
        return getAudioBusPointer (detail::Tag<FloatType>{}, buf) == nullptr && buf.numChannels > 0;
    }));
}

enum class Direction { input, output };

template <Direction direction, typename FloatType, typename Iterator>
static bool validateLayouts (Iterator first, Iterator last, const std::vector<DynamicChannelMapping>& map)
{
    if ((size_t) std::distance (first, last) > map.size())
        return false;

    auto mapIterator = map.begin();

    for (auto it = first; it != last; ++it, ++mapIterator)
    {
        auto& bus = *it;
        auto** busPtr = getAudioBusPointer (detail::Tag<FloatType>{}, bus);
        const auto expectedJuceChannels = (int) mapIterator->size();
        const auto actualVstChannels = (int) bus.numChannels;
        const auto limit = jmin (expectedJuceChannels, actualVstChannels);
        const auto anyChannelIsNull = std::any_of (busPtr, busPtr + limit, [] (auto* ptr) { return ptr == nullptr; });
        constexpr auto isInput = direction == Direction::input;

        const auto channelCountIsUsable = isInput ? expectedJuceChannels <= actualVstChannels
                                                  : actualVstChannels <= expectedJuceChannels;

        // Null channels are allowed if the bus is inactive
        if (mapIterator->isHostActive() && (anyChannelIsNull || ! channelCountIsUsable))
            return false;

        // If this is hit, the destination bus has fewer channels than the source bus.
        // As a result, some channels will 'go missing', and channel layouts may be invalid.
        jassert (actualVstChannels == expectedJuceChannels);
    }

    // If the host didn't provide the full complement of buses, it must be because the other
    // buses are all deactivated.
    return std::none_of (mapIterator, map.end(), [] (const auto& item) { return item.isHostActive(); });
}

/*
    The main purpose of this class is to remap a set of buffers provided by the VST3 host into an
    equivalent JUCE AudioBuffer using the JUCE channel layout/order.

    An instance of this class handles input and output remapping for a single data type (float or
    double), matching the FloatType template parameter.

    This is in VST3Common.h, rather than in the VST3_Wrapper.cpp, so that we can test it.

    @see ClientBufferMapper
*/
template <typename FloatType>
class ClientBufferMapperData
{
public:
    void prepare (int numChannels, int blockSize)
    {
        scratchBuffer.setSize (numChannels, blockSize);
        channels.reserve ((size_t) jmin (128, numChannels));
    }

    AudioBuffer<FloatType> getMappedBuffer (Steinberg::Vst::ProcessData& data,
                                            const std::vector<DynamicChannelMapping>& inputMap,
                                            const std::vector<DynamicChannelMapping>& outputMap)
    {
        scratchBuffer.clear();
        channels.clear();

        const auto usedChannels = countUsedClientChannels (inputMap, outputMap);

        // WaveLab workaround: This host may report the wrong number of inputs/outputs so re-count here
        const auto numVstInputs = data.inputs == nullptr ? 0
                                                         : countValidBuses<FloatType> (data.inputs, data.numInputs);

        if (! validateLayouts<Direction::input, FloatType> (data.inputs, data.inputs + numVstInputs, inputMap))
            return getBlankBuffer (usedChannels, (int) data.numSamples);

        setUpInputChannels (data, (size_t) numVstInputs, scratchBuffer, inputMap, channels);
        setUpOutputChannels (scratchBuffer, outputMap, channels);

        const auto channelPtr = channels.empty() ? scratchBuffer.getArrayOfWritePointers()
                                                 : channels.data();

        return { channelPtr, (int) channels.size(), (int) data.numSamples };
    }

private:
    static void setUpInputChannels (Steinberg::Vst::ProcessData& data,
                                    size_t numVstInputs,
                                    ScratchBuffer<FloatType>& scratchBuffer,
                                    const std::vector<DynamicChannelMapping>& map,
                                    std::vector<FloatType*>& channels)
    {
        for (size_t busIndex = 0; busIndex < map.size(); ++busIndex)
        {
            const auto& mapping = map[busIndex];

            if (! mapping.isClientActive())
                continue;

            const auto originalSize = channels.size();

            for (size_t channelIndex = 0; channelIndex < mapping.size(); ++channelIndex)
                channels.push_back (scratchBuffer.getNextChannelBuffer());

            if (mapping.isHostActive() && busIndex < numVstInputs)
            {
                auto& bus = data.inputs[busIndex];

                // Every JUCE channel must have a VST3 channel counterpart
                jassert (mapping.size() <= static_cast<size_t> (bus.numChannels));

                auto** busPtr = getAudioBusPointer (detail::Tag<FloatType>{}, bus);

                for (size_t channelIndex = 0; channelIndex < mapping.size(); ++channelIndex)
                {
                    FloatVectorOperations::copy (channels[(size_t) mapping.getJuceChannelForVst3Channel ((int) channelIndex) + originalSize],
                                                 busPtr[channelIndex],
                                                 (size_t) data.numSamples);
                }
            }
            else
            {
                for (size_t channelIndex = 0; channelIndex < mapping.size(); ++channelIndex)
                    FloatVectorOperations::clear (channels[originalSize + channelIndex], (size_t) data.numSamples);
            }
        }
    }

    static void setUpOutputChannels (ScratchBuffer<FloatType>& scratchBuffer,
                                     const std::vector<DynamicChannelMapping>& map,
                                     std::vector<FloatType*>& channels)
    {
        for (size_t i = 0, initialBusIndex = 0; i < (size_t) map.size(); ++i)
        {
            const auto& mapping = map[i];

            if (mapping.isClientActive())
            {
                for (size_t j = 0; j < mapping.size(); ++j)
                {
                    if (channels.size() <= initialBusIndex + j)
                        channels.push_back (scratchBuffer.getNextChannelBuffer());
                }

                initialBusIndex += mapping.size();
            }
        }
    }

    AudioBuffer<FloatType> getBlankBuffer (int usedChannels, int usedSamples)
    {
        // The host is ignoring the bus layout we requested, so we can't process sensibly!
        jassertfalse;

        // Return a silent buffer for the AudioProcessor to process
        for (auto i = 0; i < usedChannels; ++i)
        {
            channels.push_back (scratchBuffer.getNextChannelBuffer());
            FloatVectorOperations::clear (channels.back(), usedSamples);
        }

        return { channels.data(), (int) channels.size(), usedSamples };
    }

    std::vector<FloatType*> channels;
    ScratchBuffer<FloatType> scratchBuffer;
};

//==============================================================================
/*
    Remaps a set of buffers provided by the VST3 host into an equivalent JUCE AudioBuffer using the
    JUCE channel layout/order.

    An instance of this class can remap to either a float or double JUCE buffer, as necessary.

    Although the VST3 spec requires that the bus layout does not change while the plugin is
    activated and processing, some hosts get this wrong and try to enable/disable buses during
    playback. This class attempts to be resilient, and should cope with buses being switched on and
    off during processing.

    This is in VST3Common.h, rather than in the VST3_Wrapper.cpp, so that we can test it.

    @see ClientBufferMapper
*/
class ClientBufferMapper
{
public:
    void updateFromProcessor (const AudioProcessor& processor)
    {
        struct Pair
        {
            std::vector<DynamicChannelMapping>& map;
            bool isInput;
        };

        for (const auto& pair : { Pair { inputMap, true }, Pair { outputMap, false } })
        {
            if (pair.map.empty())
            {
                for (auto i = 0; i < processor.getBusCount (pair.isInput); ++i)
                    pair.map.emplace_back (*processor.getBus (pair.isInput, i));
            }
            else
            {
                // The number of buses cannot change after creating a VST3 plugin!
                jassert ((size_t) processor.getBusCount (pair.isInput) == pair.map.size());

                for (size_t i = 0; i < (size_t) processor.getBusCount (pair.isInput); ++i)
                {
                    pair.map[i] = [&]
                    {
                        DynamicChannelMapping replacement { *processor.getBus (pair.isInput, (int) i) };
                        replacement.setHostActive (pair.map[i].isHostActive());
                        return replacement;
                    }();
                }
            }
        }
    }

    void prepare (int blockSize)
    {
        const auto findNumChannelsWhenAllBusesEnabled = [] (const auto& map)
        {
            return std::accumulate (map.cbegin(), map.cend(), 0, [] (auto acc, const auto& item)
            {
                return acc + (int) item.size();
            });
        };

        const auto numChannels = jmax (findNumChannelsWhenAllBusesEnabled (inputMap),
                                       findNumChannelsWhenAllBusesEnabled (outputMap));

        floatData .prepare (numChannels, blockSize);
        doubleData.prepare (numChannels, blockSize);
    }

    void updateActiveClientBuses (const AudioProcessor::BusesLayout& clientBuses)
    {
        if (   (size_t) clientBuses.inputBuses .size() != inputMap .size()
            || (size_t) clientBuses.outputBuses.size() != outputMap.size())
        {
            jassertfalse;
            return;
        }

        const auto sync = [] (auto& map, auto& client)
        {
            for (size_t i = 0; i < map.size(); ++i)
            {
                jassert (client[(int) i] == AudioChannelSet::disabled() || client[(int) i] == map[i].getAudioChannelSet());
                map[i].setClientActive (client[(int) i] != AudioChannelSet::disabled());
            }
        };

        sync (inputMap,  clientBuses.inputBuses);
        sync (outputMap, clientBuses.outputBuses);
    }

    void setInputBusHostActive  (size_t bus, bool state) { setHostActive (inputMap,  bus, state); }
    void setOutputBusHostActive (size_t bus, bool state) { setHostActive (outputMap, bus, state); }

    auto& getData (detail::Tag<float>)  { return floatData; }
    auto& getData (detail::Tag<double>) { return doubleData; }

    AudioChannelSet getRequestedLayoutForInputBus (size_t bus) const
    {
        return getRequestedLayoutForBus (inputMap, bus);
    }

    AudioChannelSet getRequestedLayoutForOutputBus (size_t bus) const
    {
        return getRequestedLayoutForBus (outputMap, bus);
    }

    const std::vector<DynamicChannelMapping>& getInputMap()  const { return inputMap; }
    const std::vector<DynamicChannelMapping>& getOutputMap() const { return outputMap; }

private:
    static void setHostActive (std::vector<DynamicChannelMapping>& map, size_t bus, bool state)
    {
        if (bus < map.size())
            map[bus].setHostActive (state);
    }

    static AudioChannelSet getRequestedLayoutForBus (const std::vector<DynamicChannelMapping>& map, size_t bus)
    {
        if (bus < map.size() && map[bus].isHostActive())
            return map[bus].getAudioChannelSet();

        return AudioChannelSet::disabled();
    }

    ClientBufferMapperData<float> floatData;
    ClientBufferMapperData<double> doubleData;

    std::vector<DynamicChannelMapping> inputMap;
    std::vector<DynamicChannelMapping> outputMap;
};

//==============================================================================
/*  Holds a buffer in the JUCE channel layout, and a reference to a Vst ProcessData struct, and
    copies each JUCE channel to the appropriate host output channel when this object goes
    out of scope.
*/
template <typename FloatType>
class ClientRemappedBuffer
{
public:
    ClientRemappedBuffer (ClientBufferMapperData<FloatType>& mapperData,
                          const std::vector<DynamicChannelMapping>* inputMapIn,
                          const std::vector<DynamicChannelMapping>* outputMapIn,
                          Steinberg::Vst::ProcessData& hostData)
        : buffer (mapperData.getMappedBuffer (hostData, *inputMapIn, *outputMapIn)),
          outputMap (outputMapIn),
          data (hostData)
    {}

    ClientRemappedBuffer (ClientBufferMapper& mapperIn, Steinberg::Vst::ProcessData& hostData)
        : ClientRemappedBuffer (mapperIn.getData (detail::Tag<FloatType>{}),
                                &mapperIn.getInputMap(),
                                &mapperIn.getOutputMap(),
                                hostData)
    {}

    ~ClientRemappedBuffer()
    {
        // WaveLab workaround: This host may report the wrong number of inputs/outputs so re-count here
        const auto vstOutputs = (size_t) countValidBuses<FloatType> (data.outputs, data.numOutputs);

        if (validateLayouts<Direction::output, FloatType> (data.outputs, data.outputs + vstOutputs, *outputMap))
            copyToHostOutputBuses (vstOutputs);
        else
            clearHostOutputBuses (vstOutputs);
    }

    AudioBuffer<FloatType> buffer;

private:
    void copyToHostOutputBuses (size_t vstOutputs) const
    {
        for (size_t i = 0, juceBusOffset = 0; i < outputMap->size(); ++i)
        {
            const auto& mapping = (*outputMap)[i];

            if (mapping.isHostActive() && i < vstOutputs)
            {
                auto& bus = data.outputs[i];

                // Every VST3 channel must have a JUCE channel counterpart
                jassert (static_cast<size_t> (bus.numChannels) <= mapping.size());

                if (mapping.isClientActive())
                {
                    for (size_t j = 0; j < static_cast<size_t> (bus.numChannels); ++j)
                    {
                        auto* hostChannel = getAudioBusPointer (detail::Tag<FloatType>{}, bus)[j];
                        const auto juceChannel = juceBusOffset + (size_t) mapping.getJuceChannelForVst3Channel ((int) j);
                        FloatVectorOperations::copy (hostChannel, buffer.getReadPointer ((int) juceChannel), (size_t) data.numSamples);
                    }
                }
                else
                {
                    for (size_t j = 0; j < static_cast<size_t> (bus.numChannels); ++j)
                    {
                        auto* hostChannel = getAudioBusPointer (detail::Tag<FloatType>{}, bus)[j];
                        FloatVectorOperations::clear (hostChannel, (size_t) data.numSamples);
                    }
                }
            }

            if (mapping.isClientActive())
                juceBusOffset += mapping.size();
        }
    }

    void clearHostOutputBuses (size_t vstOutputs) const
    {
        // The host provided us with an unexpected bus layout.
        jassertfalse;

        std::for_each (data.outputs, data.outputs + vstOutputs, [this] (auto& bus)
        {
            auto** busPtr = getAudioBusPointer (detail::Tag<FloatType>{}, bus);
            std::for_each (busPtr, busPtr + bus.numChannels, [this] (auto* ptr)
            {
                if (ptr != nullptr)
                    FloatVectorOperations::clear (ptr, (int) data.numSamples);
            });
        });
    }

    const std::vector<DynamicChannelMapping>* outputMap = nullptr;
    Steinberg::Vst::ProcessData& data;

    JUCE_DECLARE_NON_COPYABLE (ClientRemappedBuffer)
    JUCE_DECLARE_NON_MOVEABLE (ClientRemappedBuffer)
};

//==============================================================================
/*
    Remaps a JUCE buffer to an equivalent VST3 layout.

    An instance of this class handles mappings for both float and double buffers, but in a single
    direction (input or output).
*/
class HostBufferMapper
{
public:
    /*  Builds a cached map of juce <-> vst3 channel mappings. */
    void prepare (std::vector<ChannelMapping> arrangements)
    {
        mappings = std::move (arrangements);

        const auto numBuses = mappings.size();
        floatBusMap .resize (numBuses);
        doubleBusMap.resize (numBuses);
        busBuffers  .resize (numBuses);

        for (auto [index, busMap] : enumerate (mappings, size_t{}))
        {
            const auto numChannels = busMap.size();
            floatBusMap [index].reserve (numChannels);
            doubleBusMap[index].reserve (numChannels);
        }
    }

    /*  Applies the mapping to an AudioBuffer using JUCE channel layout. */
    template <typename FloatType>
    Steinberg::Vst::AudioBusBuffers* getVst3LayoutForJuceBuffer (AudioBuffer<FloatType>& source)
    {
        int channelIndexOffset = 0;

        for (size_t i = 0; i < mappings.size(); ++i)
        {
            const auto& mapping = mappings[i];
            associateBufferTo (busBuffers[i], get (detail::Tag<FloatType>{})[i], source, mapping, channelIndexOffset);
            channelIndexOffset += mapping.isActive() ? (int) mapping.size() : 0;
        }

        return busBuffers.data();
    }

private:
    template <typename FloatType>
    using Bus = std::vector<FloatType*>;

    template <typename FloatType>
    using BusMap = std::vector<Bus<FloatType>>;

    static void assignRawPointer (Steinberg::Vst::AudioBusBuffers& vstBuffers, float** raw)  { vstBuffers.channelBuffers32 = raw; }
    static void assignRawPointer (Steinberg::Vst::AudioBusBuffers& vstBuffers, double** raw) { vstBuffers.channelBuffers64 = raw; }

    template <typename FloatType>
    void associateBufferTo (Steinberg::Vst::AudioBusBuffers& vstBuffers,
                            Bus<FloatType>& bus,
                            AudioBuffer<FloatType>& buffer,
                            const ChannelMapping& busMap,
                            int channelStartOffset) const
    {
        // If this is hit, we may be about to allocate memory. Ideally, this should have been
        // allocated in prepare().
        jassert (busMap.size() <= bus.capacity());

        bus.clear();

        for (size_t i = 0; i < busMap.size(); ++i)
        {
            bus.push_back (busMap.isActive() ? buffer.getWritePointer (channelStartOffset + busMap.getJuceChannelForVst3Channel ((int) i))
                                             : nullptr);
        }

        assignRawPointer (vstBuffers, bus.data());
        vstBuffers.numChannels      = (Steinberg::int32) busMap.size();
        vstBuffers.silenceFlags     = busMap.isActive() ? 0 : std::numeric_limits<Steinberg::uint64>::max();
    }

    auto& get (detail::Tag<float>)    { return floatBusMap; }
    auto& get (detail::Tag<double>)   { return doubleBusMap; }

    BusMap<float>  floatBusMap;
    BusMap<double> doubleBusMap;

    std::vector<Steinberg::Vst::AudioBusBuffers> busBuffers;
    std::vector<ChannelMapping> mappings;
};

//==============================================================================
/*  This class stores a plugin's preferred MIDI mappings.

    The IMidiMapping is normally an extension of the IEditController which
    should only be accessed from the UI thread. If we're being strict about
    things, then we shouldn't call IMidiMapping functions from the audio thread.

    This code is very similar to that found in the audioclient demo code in the
    VST3 SDK repo.
*/
class StoredMidiMapping
{
public:
    StoredMidiMapping()
    {
        for (auto& channel : channels)
            channel.resize (Steinberg::Vst::kCountCtrlNumber);
    }

    void storeMappings (Steinberg::Vst::IMidiMapping& mapping)
    {
        for (size_t channelIndex = 0; channelIndex < channels.size(); ++channelIndex)
            storeControllers (mapping, channels[channelIndex], channelIndex);
    }

    /* Returns kNoParamId if there is no mapping for this controller. */
    Steinberg::Vst::ParamID getMapping (Steinberg::int16 channel,
                                        Steinberg::Vst::CtrlNumber controller) const noexcept
    {
        return channels[(size_t) channel][(size_t) controller];
    }

private:
    // Maps controller numbers to ParamIDs
    using Controllers = std::vector<Steinberg::Vst::ParamID>;

    // Each channel may have a different CC mapping
    using Channels = std::array<Controllers, 16>;

    static void storeControllers (Steinberg::Vst::IMidiMapping& mapping, Controllers& channel, size_t channelIndex)
    {
        for (size_t controllerIndex = 0; controllerIndex < channel.size(); ++controllerIndex)
            channel[controllerIndex] = getSingleMapping (mapping, channelIndex, controllerIndex);
    }

    static Steinberg::Vst::ParamID getSingleMapping (Steinberg::Vst::IMidiMapping& mapping,
                                                     size_t channelIndex,
                                                     size_t controllerIndex)
    {
        Steinberg::Vst::ParamID result{};
        const auto returnCode = mapping.getMidiControllerAssignment (0,
                                                                     (int16) channelIndex,
                                                                     (Steinberg::Vst::CtrlNumber) controllerIndex,
                                                                     result);

        return returnCode == Steinberg::kResultTrue ? result : Steinberg::Vst::kNoParamId;
    }

    Channels channels;
};

//==============================================================================
// IMidiMapping2 passes these across the COM boundary in arrays, so their layout is the SDK's
static_assert (sizeof (Steinberg::Vst::Midi2Controller) == 2,
               "Steinberg::Vst::Midi2Controller must be the SDK's two bytes");

/*  The parameters that carry a plugin's MIDI 2.0 Registered and Assignable Controllers from a
    host that supports IMidiMapping2, which sends a plugin a controller as a change to the
    parameter assigned to it.

    A host lists a plugin's parameters once, so there is a fixed number of these proxies, and the
    message thread binds the controllers the plugin wants to them. A controller that is still
    wanted keeps its proxy. A new one takes the next free proxy after the last one taken, and a
    proxy that the same call freed only when no other is free, so a change that the host sent
    under the old assignments is unlikely to reach a different controller. The audio thread reads
    a proxy's controller with one atomic load.
*/
class Midi2ControllerProxies
{
public:
    using Assignment = VST3ClientExtensions::Midi2ControllerAssignment;

    /*  Makes the given number of proxies, all free. This allocates, so it must not be called once
        the audio thread can read a proxy.
    */
    void setNumProxies (size_t numProxies)
    {
        bindings = std::vector<std::atomic<uint32_t>> (numProxies);
        nextToTry = 0;
    }

    size_t getNumProxies() const noexcept { return bindings.size(); }

    /*  Message thread. Binds each controller in the list to a proxy, and frees the proxies of the
        controllers that aren't in it. An entry that is out of range or repeated is ignored, and so
        is any after the proxies have run out. Returns the number of controllers bound.
    */
    size_t assign (const std::vector<Assignment>& wanted)
    {
        std::vector<Assignment> accepted;
        accepted.reserve (std::min (wanted.size(), bindings.size()));

        for (const auto& controller : wanted)
        {
            if (accepted.size() == bindings.size())
                break;

            if (isInRange (controller) && std::find (accepted.begin(), accepted.end(), controller) == accepted.end())
                accepted.push_back (controller);
        }

        std::vector<bool> isBound (accepted.size(), false);
        std::vector<bool> wasJustFreed (bindings.size(), false);

        for (size_t i = 0; i < bindings.size(); ++i)
        {
            const auto current = unpack (bindings[i].load (std::memory_order_relaxed));

            if (! current.has_value())
                continue;

            const auto iter = std::find (accepted.begin(), accepted.end(), *current);

            if (iter != accepted.end())
            {
                isBound[(size_t) std::distance (accepted.begin(), iter)] = true;
                continue;
            }

            bindings[i].store (0, std::memory_order_relaxed);
            wasJustFreed[i] = true;
        }

        const auto bindToFreeProxy = [&] (const Assignment& controller, bool canTakeJustFreed)
        {
            for (size_t tried = 0; tried < bindings.size(); ++tried)
            {
                const auto index = nextToTry;
                nextToTry = (nextToTry + 1) % bindings.size();

                if (bindings[index].load (std::memory_order_relaxed) == 0 && (canTakeJustFreed || ! wasJustFreed[index]))
                {
                    bindings[index].store (pack (controller), std::memory_order_relaxed);
                    return true;
                }
            }

            return false;
        };

        for (size_t i = 0; i < accepted.size(); ++i)
        {
            if (! isBound[i] && ! bindToFreeProxy (accepted[i], false))
                bindToFreeProxy (accepted[i], true);
        }

        return accepted.size();
    }

    /*  Message thread. Returns the number of proxies that carry a controller. */
    Steinberg::uint32 getNumBound() const noexcept
    {
        return (Steinberg::uint32) std::count_if (bindings.begin(), bindings.end(), [] (const auto& binding)
        {
            return binding.load (std::memory_order_relaxed) != 0;
        });
    }

    /*  Message thread. Writes the proxies that carry a controller, in order, into a list that the
        host allocated, as many as it has room for. The first proxy has the given parameter ID and
        the rest follow it. Returns the number of entries written.
    */
    Steinberg::uint32 fillAssignmentList (const Steinberg::Vst::Midi2ControllerParamIDAssignmentList& list,
                                          Steinberg::Vst::ParamID firstID) const noexcept
    {
        if (list.map == nullptr)
            return 0;

        Steinberg::uint32 numWritten = 0;

        for (size_t i = 0; i < bindings.size() && numWritten < list.count; ++i)
        {
            if (const auto controller = unpack (bindings[i].load (std::memory_order_relaxed)))
            {
                auto& entry = list.map[numWritten++];
                entry.pId                   = firstID + (Steinberg::Vst::ParamID) i;
                entry.busIndex              = 0;
                entry.channel               = (Steinberg::Vst::MidiChannel) controller->channel;
                entry.controller.bank       = (Steinberg::uint8) (controller->bank & 0x7f);
                entry.controller.registered = controller->registered ? 1 : 0;
                entry.controller.index      = (Steinberg::uint8) (controller->index & 0x7f);
                entry.controller.reserved   = 0;
            }
        }

        return numWritten;
    }

    /*  Audio thread. Returns the controller that a proxy carries, or nothing if it's free. */
    std::optional<Assignment> getAssignment (size_t proxyIndex) const noexcept
    {
        if (proxyIndex >= bindings.size())
            return {};

        return unpack (bindings[proxyIndex].load (std::memory_order_relaxed));
    }

    /*  The control changes that make up a controller in MIDI 1.0, as {number, value} pairs: 101
        and 100 for a Registered Controller or 99 and 98 for an Assignable one, holding its bank
        and index, then the 14-bit value in 6 and 38.
    */
    static std::array<std::pair<uint8_t, uint8_t>, 4> getControlChanges (const Assignment& controller,
                                                                         uint32_t value32) noexcept
    {
        const auto value14 = ump::Conversion::scaleTo14 (value32);

        return { { { (uint8_t) (controller.registered ? 101 : 99), (uint8_t) (controller.bank & 0x7f) },
                   { (uint8_t) (controller.registered ? 100 : 98), (uint8_t) (controller.index & 0x7f) },
                   { (uint8_t) 6,  (uint8_t) (value14 >> 7) },
                   { (uint8_t) 38, (uint8_t) (value14 & 0x7f) } } };
    }

    /*  Adds a controller's change to a MidiBuffer, for a processor that doesn't use Universal MIDI
        Packets, as the four control changes of its RPN or NRPN.
    */
    static void addToMidiBuffer (MidiBuffer& result, const Assignment& controller, uint32_t value32, int sampleOffset)
    {
        for (const auto& [number, value] : getControlChanges (controller, value32))
            result.addEvent (MidiMessage::controllerEvent ((controller.channel & 0xf) + 1, number, value), sampleOffset);
    }

private:
    static constexpr uint32_t boundFlag = (uint32_t) 1 << 31;

    static bool isInRange (const Assignment& controller) noexcept
    {
        return controller.channel < 16 && controller.bank < 128 && controller.index < 128;
    }

    static uint32_t pack (const Assignment& controller) noexcept
    {
        return boundFlag
             | ((uint32_t) controller.channel << 16)
             | (controller.registered ? ((uint32_t) 1 << 15) : 0)
             | ((uint32_t) controller.bank << 7)
             | (uint32_t) controller.index;
    }

    static std::optional<Assignment> unpack (uint32_t word) noexcept
    {
        if ((word & boundFlag) == 0)
            return {};

        Assignment controller;
        controller.channel    = (uint8_t) ((word >> 16) & 0xf);
        controller.registered = ((word >> 15) & 1) != 0;
        controller.bank       = (uint8_t) ((word >> 7) & 0x7f);
        controller.index      = (uint8_t) (word & 0x7f);
        return controller;
    }

    std::vector<std::atomic<uint32_t>> bindings;
    size_t nextToTry = 0;
};

//==============================================================================
class MidiEventList  : public Steinberg::Vst::IEventList
{
public:
    MidiEventList() = default;
    virtual ~MidiEventList() = default;

    JUCE_DECLARE_VST3_COM_REF_METHODS
    JUCE_DECLARE_VST3_COM_QUERY_METHODS

    //==============================================================================
    void clear()
    {
        events.clearQuick();
    }

    Steinberg::int32 PLUGIN_API getEventCount() override
    {
        return (Steinberg::int32) events.size();
    }

    // NB: This has to cope with out-of-range indexes from some plugins.
    Steinberg::tresult PLUGIN_API getEvent (Steinberg::int32 index, Steinberg::Vst::Event& e) override
    {
        if (isPositiveAndBelow ((int) index, events.size()))
        {
            e = events.getReference ((int) index);
            return Steinberg::kResultTrue;
        }

        return Steinberg::kResultFalse;
    }

    Steinberg::tresult PLUGIN_API addEvent (Steinberg::Vst::Event& e) override
    {
        events.add (e);
        return Steinberg::kResultTrue;
    }

    //==============================================================================
    static void toMidiBuffer (MidiBuffer& result, Steinberg::Vst::IEventList& eventList)
    {
        const auto numEvents = eventList.getEventCount();

        for (Steinberg::int32 i = 0; i < numEvents; ++i)
        {
            Steinberg::Vst::Event e;

            if (eventList.getEvent (i, e) != Steinberg::kResultOk)
                continue;

            if (const auto message = toMidiMessage (e))
                result.addEvent (*message, e.sampleOffset);
        }
    }

    template <typename Callback>
    static void hostToPluginEventList (Steinberg::Vst::IEventList& result,
                                       MidiBuffer& midiBuffer,
                                       StoredMidiMapping& mapping,
                                       Callback&& callback)
    {
        toEventList (result, midiBuffer, &mapping, callback);
    }

    static void pluginToHostEventList (Steinberg::Vst::IEventList& result, MidiBuffer& midiBuffer)
    {
        toEventList (result, midiBuffer, nullptr, [] (auto&&...) {});
    }

    class UMPConverter;

private:
    enum class EventConversionKind
    {
        // Hosted plugins don't expect to receive LegacyMIDICCEvents messages from the host,
        // so if we're converting midi from the host to an eventlist, this mode will avoid
        // converting to Legacy events where possible.
        hostToPlugin,

        // If plugins generate MIDI internally, then where possible we should preserve
        // these messages as LegacyMIDICCOut events.
        pluginToHost
    };

    template <typename Callback>
    static bool sendMappedParameter (const MidiMessage& msg,
                                     StoredMidiMapping* midiMapping,
                                     Callback&& callback)
    {
        if (midiMapping == nullptr)
            return false;

        const auto controlEvent = toVst3ControlEvent (msg);

        if (! controlEvent.has_value())
            return false;

        const auto controlParamID = midiMapping->getMapping (createSafeChannel (msg.getChannel()),
                                                             controlEvent->controllerNumber);

        if (controlParamID != Steinberg::Vst::kNoParamId)
            callback (controlParamID, (float) controlEvent->paramValue, msg.getTimeStamp());

        return true;
    }

    template <typename Callback>
    static void processMidiMessage (Steinberg::Vst::IEventList& result,
                                    const MidiMessageMetadata metadata,
                                    StoredMidiMapping* midiMapping,
                                    Callback&& callback)
    {
        const auto msg = metadata.getMessage();

        if (sendMappedParameter (msg, midiMapping, std::forward<Callback> (callback)))
            return;

        const auto kind = midiMapping != nullptr ? EventConversionKind::hostToPlugin
                                                 : EventConversionKind::pluginToHost;

        auto maybeEvent = createVstEvent (msg, metadata.data, kind);

        if (! maybeEvent.hasValue())
            return;

        maybeEvent->busIndex = 0;
        maybeEvent->sampleOffset = metadata.samplePosition;
        result.addEvent (*maybeEvent);
    }

    /*  If mapping is non-null, the conversion is assumed to be host-to-plugin, or otherwise
        plugin-to-host.
    */
    template <typename Callback>
    static void toEventList (Steinberg::Vst::IEventList& result,
                             MidiBuffer& midiBuffer,
                             StoredMidiMapping* midiMapping,
                             Callback&& callback)
    {
        enum { maxNumEvents = 2048 }; // Steinberg's Host Checker states that no more than 2048 events are allowed at once
        int numEvents = 0;

        for (const auto metadata : midiBuffer)
        {
            if (++numEvents > maxNumEvents)
                break;

            processMidiMessage (result, metadata, midiMapping, std::forward<Callback> (callback));
        }
    }

    Array<Steinberg::Vst::Event, CriticalSection> events;
    Atomic<int> refCount;

    static Steinberg::int16 createSafeChannel (int channel) noexcept  { return (Steinberg::int16) jlimit (0, 15, channel - 1); }
    static int createSafeChannel (Steinberg::int16 channel) noexcept  { return (int) jlimit (1, 16, channel + 1); }

    static Steinberg::int16 createSafeNote (int note) noexcept        { return (Steinberg::int16) jlimit (0, 127, note); }
    static int createSafeNote (Steinberg::int16 note) noexcept        { return jlimit (0, 127, (int) note); }

    static float normaliseMidiValue (int value) noexcept              { return jlimit (0.0f, 1.0f, (float) value / 127.0f); }
    static int denormaliseToMidiValue (float value) noexcept          { return roundToInt (jlimit (0.0f, 127.0f, value * 127.0f)); }

    static Steinberg::Vst::Event createNoteOnEvent (Steinberg::int16 channel,
                                                    Steinberg::int16 pitch,
                                                    float velocity) noexcept
    {
        Steinberg::Vst::Event e{};
        e.type              = Steinberg::Vst::Event::kNoteOnEvent;
        e.noteOn.channel    = channel;
        e.noteOn.pitch      = pitch;
        e.noteOn.velocity   = velocity;
        e.noteOn.length     = 0;
        e.noteOn.tuning     = 0.0f;
        e.noteOn.noteId     = -1;
        return e;
    }

    static Steinberg::Vst::Event createNoteOnEvent (const MidiMessage& msg) noexcept
    {
        return createNoteOnEvent (createSafeChannel (msg.getChannel()),
                                  createSafeNote (msg.getNoteNumber()),
                                  normaliseMidiValue (msg.getVelocity()));
    }

    static Steinberg::Vst::Event createNoteOffEvent (Steinberg::int16 channel,
                                                     Steinberg::int16 pitch,
                                                     float velocity) noexcept
    {
        Steinberg::Vst::Event e{};
        e.type              = Steinberg::Vst::Event::kNoteOffEvent;
        e.noteOff.channel   = channel;
        e.noteOff.pitch     = pitch;
        e.noteOff.velocity  = velocity;
        e.noteOff.tuning    = 0.0f;
        e.noteOff.noteId    = -1;
        return e;
    }

    static Steinberg::Vst::Event createNoteOffEvent (const MidiMessage& msg) noexcept
    {
        return createNoteOffEvent (createSafeChannel (msg.getChannel()),
                                   createSafeNote (msg.getNoteNumber()),
                                   normaliseMidiValue (msg.getVelocity()));
    }

    static Steinberg::Vst::Event createSysExEvent (const uint8* data, int size) noexcept
    {
        Steinberg::Vst::Event e{};
        e.type          = Steinberg::Vst::Event::kDataEvent;
        e.data.bytes    = data;
        e.data.size     = (uint32) size;
        e.data.type     = Steinberg::Vst::DataEvent::kMidiSysEx;
        return e;
    }

    static Steinberg::Vst::Event createSysExEvent (const MidiMessage& msg, const uint8* data) noexcept
    {
        jassert (msg.isSysEx());

        return createSysExEvent (data, msg.getRawDataSize());
    }

    static Steinberg::Vst::Event createLegacyMIDIEvent (int channel, int controlNumber, int value, int value2 = 0)
    {
        Steinberg::Vst::Event e{};
        e.type                      = Steinberg::Vst::Event::kLegacyMIDICCOutEvent;
        e.midiCCOut.channel         = Steinberg::int8 (createSafeChannel (channel));
        e.midiCCOut.controlNumber   = uint8 (jlimit (0, 255, controlNumber));
        e.midiCCOut.value           = Steinberg::int8 (createSafeNote (value));
        e.midiCCOut.value2          = Steinberg::int8 (createSafeNote (value2));
        return e;
    }

    static Steinberg::Vst::Event createPolyPressureEvent (const MidiMessage& msg)
    {
        Steinberg::Vst::Event e{};
        e.type                      = Steinberg::Vst::Event::kPolyPressureEvent;
        e.polyPressure.channel      = createSafeChannel (msg.getChannel());
        e.polyPressure.pitch        = createSafeNote (msg.getNoteNumber());
        e.polyPressure.pressure     = normaliseMidiValue (msg.getAfterTouchValue());
        e.polyPressure.noteId       = -1;
        return e;
    }

    static Steinberg::Vst::Event createChannelPressureEvent (const MidiMessage& msg) noexcept
    {
        return createLegacyMIDIEvent (msg.getChannel(),
                                      Steinberg::Vst::kAfterTouch,
                                      msg.getChannelPressureValue());
    }

    static Steinberg::Vst::Event createControllerEvent (const MidiMessage& msg) noexcept
    {
        return createLegacyMIDIEvent (msg.getChannel(),
                                      msg.getControllerNumber(),
                                      msg.getControllerValue());
    }

    static Steinberg::Vst::Event createCtrlPolyPressureEvent (const MidiMessage& msg) noexcept
    {
        return createLegacyMIDIEvent (msg.getChannel(),
                                      Steinberg::Vst::kCtrlPolyPressure,
                                      msg.getNoteNumber(),
                                      msg.getAfterTouchValue());
    }

    static Steinberg::Vst::Event createPitchWheelEvent (const MidiMessage& msg) noexcept
    {
        return createLegacyMIDIEvent (msg.getChannel(),
                                      Steinberg::Vst::kPitchBend,
                                      msg.getRawData()[1],
                                      msg.getRawData()[2]);
    }

    static Steinberg::Vst::Event createProgramChangeEvent (const MidiMessage& msg) noexcept
    {
        return createLegacyMIDIEvent (msg.getChannel(),
                                      Steinberg::Vst::kCtrlProgramChange,
                                      msg.getProgramChangeNumber());
    }

    static Steinberg::Vst::Event createCtrlQuarterFrameEvent (const MidiMessage& msg) noexcept
    {
        return createLegacyMIDIEvent (msg.getChannel(),
                                      Steinberg::Vst::kCtrlQuarterFrame,
                                      msg.getQuarterFrameValue());
    }

    static Optional<Steinberg::Vst::Event> createVstEvent (const MidiMessage& msg,
                                                           const uint8* midiEventData,
                                                           EventConversionKind kind) noexcept
    {
        if (msg.isNoteOn())
            return createNoteOnEvent (msg);

        if (msg.isNoteOff())
            return createNoteOffEvent (msg);

        if (msg.isSysEx())
            return createSysExEvent (msg, midiEventData);

        if (msg.isChannelPressure())
            return createChannelPressureEvent (msg);

        if (msg.isPitchWheel())
            return createPitchWheelEvent (msg);

        if (msg.isProgramChange())
            return createProgramChangeEvent (msg);

        if (msg.isController())
            return createControllerEvent (msg);

        if (msg.isQuarterFrame())
            return createCtrlQuarterFrameEvent (msg);

        if (msg.isAftertouch())
        {
            switch (kind)
            {
                case EventConversionKind::hostToPlugin:
                    return createPolyPressureEvent (msg);

                case EventConversionKind::pluginToHost:
                    return createCtrlPolyPressureEvent (msg);
            }

            jassertfalse;
            return {};
        }

        return {};
    }

    static Optional<MidiMessage> toMidiMessage (const Steinberg::Vst::LegacyMIDICCOutEvent& e)
    {
        if (e.controlNumber <= 127)
            return MidiMessage::controllerEvent (createSafeChannel (int16 (e.channel)),
                                                 createSafeNote (int16 (e.controlNumber)),
                                                 createSafeNote (int16 (e.value)));

        switch (e.controlNumber)
        {
            case Steinberg::Vst::kAfterTouch:
                return MidiMessage::channelPressureChange (createSafeChannel (int16 (e.channel)),
                                                           createSafeNote (int16 (e.value)));

            case Steinberg::Vst::kPitchBend:
                return MidiMessage::pitchWheel (createSafeChannel (int16 (e.channel)),
                                                (e.value & 0x7f) | ((e.value2 & 0x7f) << 7));

            case Steinberg::Vst::kCtrlProgramChange:
                return MidiMessage::programChange (createSafeChannel (int16 (e.channel)),
                                                   createSafeNote (int16 (e.value)));

            case Steinberg::Vst::kCtrlQuarterFrame:
                return MidiMessage::quarterFrame (createSafeChannel (int16 (e.channel)),
                                                  createSafeNote (int16 (e.value)));

            case Steinberg::Vst::kCtrlPolyPressure:
                return MidiMessage::aftertouchChange (createSafeChannel (int16 (e.channel)),
                                                      createSafeNote (int16 (e.value)),
                                                      createSafeNote (int16 (e.value2)));

            default:
                // If this is hit, we're trying to convert a LegacyMIDICCOutEvent with an unknown controlNumber.
                jassertfalse;
                return {};
        }
    }

    static bool isSysExMessage (const Steinberg::Vst::DataEvent& e)
    {
        if (e.type != Steinberg::Vst::DataEvent::kMidiSysEx || e.size < 2)
        {
            // Only sysex data messages can be converted to MIDI
            jassertfalse;
            return false;
        }

        const auto header = e.bytes[0];
        const auto footer = e.bytes[e.size - 1];

        if (header != 0xf0 || footer != 0xf7)
        {
            // The sysex header/footer bytes are missing
            jassertfalse;
            return false;
        }

        return true;
    }

    static Optional<MidiMessage> toMidiMessage (const Steinberg::Vst::DataEvent& e)
    {
        if (! isSysExMessage (e))
            return {};

        return MidiMessage::createSysExMessage (e.bytes + 1, (int) e.size - 2);
    }

    static Optional<MidiMessage> toMidiMessage (const Steinberg::Vst::Event& e)
    {
        switch (e.type)
        {
            case Steinberg::Vst::Event::kNoteOnEvent:
                return MidiMessage::noteOn (createSafeChannel (e.noteOn.channel),
                                            createSafeNote (e.noteOn.pitch),
                                            (Steinberg::uint8) denormaliseToMidiValue (e.noteOn.velocity));

            case Steinberg::Vst::Event::kNoteOffEvent:
                return MidiMessage::noteOff (createSafeChannel (e.noteOff.channel),
                                             createSafeNote (e.noteOff.pitch),
                                             (Steinberg::uint8) denormaliseToMidiValue (e.noteOff.velocity));

            case Steinberg::Vst::Event::kPolyPressureEvent:
                return MidiMessage::aftertouchChange (createSafeChannel (e.polyPressure.channel),
                                                      createSafeNote (e.polyPressure.pitch),
                                                      (Steinberg::uint8) denormaliseToMidiValue (e.polyPressure.pressure));

            case Steinberg::Vst::Event::kDataEvent:
                return toMidiMessage (e.data);

            case Steinberg::Vst::Event::kLegacyMIDICCOutEvent:
                return toMidiMessage (e.midiCCOut);

            case Steinberg::Vst::Event::kNoteExpressionValueEvent:
            case Steinberg::Vst::Event::kNoteExpressionTextEvent:
            case Steinberg::Vst::Event::kNoteExpressionIntValueEvent:
            case Steinberg::Vst::Event::kChordEvent:
            case Steinberg::Vst::Event::kScaleEvent:
                return {};

            default:
                break;
        }

        // If this is hit, we've been sent an event type that doesn't exist in the VST3 spec.
        jassertfalse;
        return {};
    }

    //==============================================================================
    struct Vst3MidiControlEvent
    {
        Steinberg::Vst::CtrlNumber controllerNumber;
        Steinberg::Vst::ParamValue paramValue;
    };

    static std::optional<Vst3MidiControlEvent> toVst3ControlEvent (const MidiMessage& msg)
    {
        if (msg.isController())
            return Vst3MidiControlEvent { (Steinberg::Vst::CtrlNumber) msg.getControllerNumber(), msg.getControllerValue() / 127.0 };

        if (msg.isPitchWheel())
            return Vst3MidiControlEvent { Steinberg::Vst::kPitchBend, msg.getPitchWheelValue() / 16383.0};

        if (msg.isChannelPressure())
            return Vst3MidiControlEvent { Steinberg::Vst::kAfterTouch, msg.getChannelPressureValue() / 127.0};

        return {};
    }

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MidiEventList)
};

//==============================================================================
/*  Converts between the events that a VST3 host exchanges with a plugin and the Universal MIDI
    Packets of a plugin whose AudioProcessor receives its MIDI in a UMPBuffer.

    VST3 sends a note-off as an event of its own, so a MIDI 1.0 note-on gets a velocity of at least
    1, as it does in JUCE's MIDI 2.0 to MIDI 1.0 translation, rather than becoming a note-off.

    Using the MIDI 2.0 protocol, note expression becomes Registered Per-Note Controllers that hold
    VST3's normalised values, apart from tuning, which becomes the note's pitch as Pitch 7.25. As in
    the MidiBuffer version, the tuning of a note-on event isn't passed on. Note expression refers to
    a note by its ID, whereas a per-note message refers to it by its channel and key, so the
    converter keeps track of the notes that are playing from one block to the next. A per-note
    controller stays with its key until Per-Note Management detaches and resets it, so the converter
    sends that message before a note-on on a key that has received any.

    A host only sends the types of note expression that a plugin declares in its
    INoteExpressionController, which a plugin can provide with
    VST3ClientExtensions::queryIEditController().
*/
class MidiEventList::UMPConverter
{
public:
    /*  Prepares for a new stream of blocks for a processor that uses the given protocol.
        This allocates, so it must not be called on the audio thread.
    */
    void reset (ump::PacketProtocol newProtocol)
    {
        protocol = newProtocol;
        translator.reset();
        pendingPackets.ensureSize (2048);
        pendingPackets.clear();
        numPlayingNotes = 0;
        keysWithControllers.fill (false);
        sysExData.clear();
        sysExData.reserve (numSysExBytesToReserve);
    }

    /*  Adds a packet for each event that the processor's protocol can represent. */
    void toUMPBuffer (UMPBuffer& result, Steinberg::Vst::IEventList& eventList)
    {
       #if JUCE_VST3_MIDI2_NOTE_ON_ATTRIBUTES
        collectNoteOnAttributes (eventList);
       #endif

        const auto numEvents = eventList.getEventCount();

        for (Steinberg::int32 i = 0; i < numEvents; ++i)
        {
            Steinberg::Vst::Event e;

            if (eventList.getEvent (i, e) == Steinberg::kResultOk)
                addPackets (result, e);
        }
    }

    /*  Adds a packet for a parameter that IMidiMapping assigns to a MIDI controller, where the
        channel is between 1 and 16, and the controller may also be kAfterTouch or kPitchBend.
        Using the MIDI 2.0 protocol, the packet waits for addPendingPackets().
    */
    void addController (UMPBuffer& result, int channel, int controller, double value, int sampleOffset)
    {
        // Both branches cast the value to an integer, which is undefined for NaN, infinity and
        // anything beyond the integer's range, so NaN becomes 0 and the rest is clamped first
        value = std::isnan (value) ? 0.0 : jlimit (0.0, 1.0, value);

        const auto umpChannel = (uint8_t) (jlimit (1, 16, channel) - 1);

        // MIDI 2.0 replaces bank select, and the controllers that make up RPNs and NRPNs, with other
        // messages, which addPendingPackets() builds. MIDI 2.0 only selects a bank in a program change,
        // which IMidiMapping doesn't carry, so bank select from a parameter never reaches a processor
        // that uses MIDI 2.0 unless the host also sends a program change event
        if (protocol == ump::PacketProtocol::MIDI_1_0 || isReplacedInMidi2 (controller))
        {
            // The values are scaled in the same way as those in a MidiBuffer
            const auto value7  = (uint8_t)  jlimit (0, 127,    (int) (value * 128.0));
            const auto value14 = (uint16_t) jlimit (0, 0x3fff, (int) (value * 0x4000));

            const auto packet = [&]
            {
                if (controller == Steinberg::Vst::kAfterTouch)
                    return ump::Factory::makeChannelPressureV1 (0, umpChannel, value7);

                if (controller == Steinberg::Vst::kPitchBend)
                    return ump::Factory::makePitchBend (0, umpChannel, value14);

                return ump::Factory::makeControlChangeV1 (0, umpChannel, (uint8_t) controller, value7);
            }();

            addOrHoldPacket (result, ump::View (packet.data()), sampleOffset);
            return;
        }

        // Narrowing these values to 7 or 14 bits gives the values that MIDI 1.0 would have
        const auto packet = [&]
        {
            const auto value32 = (uint32_t) jlimit (0.0, max32BitValue, value * (max32BitValue + 1.0));

            if (controller == Steinberg::Vst::kAfterTouch)
                return ump::Factory::makeChannelPressureV2 (0, umpChannel, value32);

            if (controller == Steinberg::Vst::kPitchBend)
                return ump::Factory::makePitchBendV2 (0, umpChannel, value32);

            return ump::Factory::makeControlChangeV2 (0, umpChannel, (uint8_t) controller, value32);
        }();

        addOrHoldPacket (result, ump::View (packet.data()), sampleOffset);
    }

    /*  Adds the packets for a change to a parameter that carries a MIDI 2.0 controller from
        IMidiMapping2 (see Midi2ControllerProxies). Using the MIDI 2.0 protocol, this is one
        Registered or Assignable Controller with the full 32-bit value, which waits for
        addPendingPackets() as the other controllers do. Using MIDI 1.0, it's the RPN or NRPN as
        four control changes, in order.
    */
    void addMidi2Controller (UMPBuffer& result,
                             const Midi2ControllerProxies::Assignment& controller,
                             uint32_t value32,
                             int sampleOffset)
    {
        const auto channel = (uint8_t) (controller.channel & 0xf);

        if (protocol == ump::PacketProtocol::MIDI_2_0)
        {
            const auto packet = controller.registered
                              ? ump::Factory::makeRegisteredControllerV2 (0, channel, controller.bank, controller.index, value32)
                              : ump::Factory::makeAssignableControllerV2 (0, channel, controller.bank, controller.index, value32);

            addOrHoldPacket (result, ump::View (packet.data()), sampleOffset);
            return;
        }

        for (const auto& [number, value] : Midi2ControllerProxies::getControlChanges (controller, value32))
        {
            const auto packet = ump::Factory::makeControlChangeV1 (0, channel, number, value);
            addOrHoldPacket (result, ump::View (packet.data()), sampleOffset);
        }
    }

    /*  Using the MIDI 2.0 protocol, adds the block's packets, which wait until all of its controllers
        and events have been added so that those using MIDI 1.0 are translated in time order. This
        must be called once for each block, after toUMPBuffer(), addController() and
        addMidi2Controller().
    */
    void addPendingPackets (UMPBuffer& result)
    {
        for (const auto metadata : pendingPackets)
        {
            translator.dispatch (metadata.packet, [&] (const ump::View& translated)
            {
                result.addPacket (translated, metadata.samplePosition);
            });
        }

        pendingPackets.clear();
    }

    /*  The 32-bit value of a normalised VST3 value, which is what a change to a parameter that
        carries a MIDI 2.0 controller holds.
    */
    static uint32_t denormaliseTo32Bit (double value) noexcept
    {
        return clampTo32Bit (std::round (value * max32BitValue));
    }

    /*  Adds an event for each packet that has an equivalent among the events that a plugin can
        send to a host. As in the MidiBuffer version, MIDI 1.0 messages other than notes become
        LegacyMIDICCOutEvents, and MIDI 2.0 messages other than notes are translated to MIDI 1.0
        first. A SysEx message is only sent if all of its packets are in the buffer.
    */
    void pluginToHostEventList (Steinberg::Vst::IEventList& result, const UMPBuffer& packets)
    {
        // Steinberg's Host Checker states that no more than 2048 events are allowed at once
        constexpr auto maxNumEvents = 2048;
        auto numEvents = 0;

        const auto addEvent = [&] (Steinberg::Vst::Event e, int samplePosition)
        {
            if (++numEvents > maxNumEvents)
                return;

            e.busIndex = 0;
            e.sampleOffset = samplePosition;
            result.addEvent (e);
        };

        const auto addMidi1Event = [&] (const ump::View& packet, int samplePosition)
        {
            const auto message = ump::SingleGroupMidi1ToBytestreamExtractor::fromUmp (ump::PacketX1 { packet[0] });

            if (const auto e = createVstEvent (message, message.getRawData(), EventConversionKind::pluginToHost))
                addEvent (*e, samplePosition);
        };

        // The host reads the events after process() returns, so the SysEx data mustn't move once an
        // event points to it. This only allocates if the processor sends more SysEx than reset() allowed for
        size_t numSysExBytes = 0;

        for (const auto metadata : packets)
            if (ump::Utils::getMessageType (metadata.packet[0]) == ump::Utils::MessageKind::sysex7)
                numSysExBytes += maxNumBytesPerSysExPacket;

        sysExData.clear();
        sysExData.reserve (numSysExBytes);
        std::optional<size_t> sysExStart;

        for (const auto metadata : packets)
        {
            if (numEvents >= maxNumEvents)
                break;

            const auto& packet = metadata.packet;
            const auto samplePosition = metadata.samplePosition;

            switch (ump::Utils::getMessageType (packet[0]))
            {
                case ump::Utils::MessageKind::commonRealtime:
                case ump::Utils::MessageKind::channelVoice1:
                    addMidi1Event (packet, samplePosition);
                    break;

                case ump::Utils::MessageKind::channelVoice2:
                {
                    const auto status = ump::Utils::getStatus (packet[0]);

                    // VST3 has no events for the MIDI 2.0 messages that MIDI 1.0 can't represent,
                    // such as per-note controllers
                    if (status != std::byte { 0x8 } && status != std::byte { 0x9 })
                    {
                        ump::Conversion::midi2ToMidi1DefaultTranslation (packet, [&] (const ump::View& midi1)
                        {
                            addMidi1Event (midi1, samplePosition);
                        });

                        break;
                    }

                    const auto channel  = (Steinberg::int16) ump::Utils::getChannel (packet[0]);
                    const auto pitch    = (Steinberg::int16) (ump::Utils::U8<2>::get (packet[0]) & 0x7f);
                    const auto velocity = (float) ump::Utils::U16<0>::get (packet[1]) / 65535.0f;

                    addEvent (status == std::byte { 0x9 } ? createNoteOnEvent (channel, pitch, velocity)
                                                          : createNoteOffEvent (channel, pitch, velocity),
                              samplePosition);
                    break;
                }

                case ump::Utils::MessageKind::sysex7:
                {
                    const auto kind = ump::SysEx7::Kind ((uint8_t) ump::Utils::getStatus (packet[0]));
                    const auto bytes = ump::SysEx7::getDataBytes (ump::PacketX2 { packet[0], packet[1] });

                    if (kind == ump::SysEx7::Kind::complete || kind == ump::SysEx7::Kind::begin)
                    {
                        sysExStart = sysExData.size();
                        sysExData.push_back (0xf0);
                    }

                    if (! sysExStart.has_value())
                        break;

                    for (uint8_t i = 0; i < bytes.size; ++i)
                        sysExData.push_back ((uint8) bytes.data[i]);

                    if (kind == ump::SysEx7::Kind::complete || kind == ump::SysEx7::Kind::end)
                    {
                        sysExData.push_back (0xf7);

                        const auto size = (int) (sysExData.size() - *sysExStart);
                        addEvent (createSysExEvent (sysExData.data() + *sysExStart, size), samplePosition);
                        sysExStart.reset();
                    }

                    break;
                }

                case ump::Utils::MessageKind::utility:
                case ump::Utils::MessageKind::sysex8:
                case ump::Utils::MessageKind::stream:
                    break;
            }
        }
    }

private:
    struct PlayingNote
    {
        Steinberg::int32 noteId;
        uint8_t channel, key;
    };

    struct PerNoteController
    {
        uint8_t index;
        uint32_t data;
    };

    void addPackets (UMPBuffer& result, const Steinberg::Vst::Event& e)
    {
        const auto samplePosition = (int) e.sampleOffset;
        const auto usesMidi1 = protocol == ump::PacketProtocol::MIDI_1_0;

        const auto addPacket = [&] (const auto& packet)
        {
            addOrHoldPacket (result, ump::View (packet.data()), samplePosition);
        };

        switch (e.type)
        {
            case Steinberg::Vst::Event::kNoteOnEvent:
            {
                const auto channel = getChannel (e.noteOn.channel);
                const auto key = getKey (e.noteOn.pitch);
                const auto velocity = e.noteOn.velocity;

                if (usesMidi1)
                {
                    const auto velocity7 = jmax (uint8_t { 1 }, denormaliseTo7Bit (velocity));
                    addPacket (ump::Factory::makeNoteOnV1 (0, channel, key, velocity7));
                    return;
                }

                // A per-note message addresses a note by its channel and key, so this note takes the key over
                // from any that are still playing there, which can then no longer receive note expression
                const auto isOnKey = [&] (const PlayingNote& note) { return note.channel == channel && note.key == key; };
                const auto keyWasPlaying = std::any_of (playingNotes.begin(),
                                                        playingNotes.begin() + (std::ptrdiff_t) numPlayingNotes,
                                                        isOnKey);
                removePlayingNotes (isOnKey);
                addPlayingNote (e.noteOn.noteId, channel, key);

                // Otherwise, the per-note controllers of an earlier note on this key would apply to this one, and
                // this note's controllers would apply to the earlier note
                if (keyWasPlaying || keysWithControllers[getKeyIndex (channel, key)])
                {
                    addPacket (ump::Factory::makePerNoteManagementV2 (0, channel, key, detachAndResetControllers));
                    keysWithControllers[getKeyIndex (channel, key)] = false;
                }

                auto attribute = ump::Factory::NoteAttributeKind::none;
                uint16_t attributeData = 0;

               #if JUCE_VST3_MIDI2_NOTE_ON_ATTRIBUTES
                if (const auto* found = findNoteOnAttribute (e.noteOn.noteId))
                {
                    attribute = found->kind;
                    attributeData = found->data;
                }
               #endif

                addPacket (ump::Factory::makeNoteOnV2 (0, channel, key, attribute,
                                                       denormaliseTo16Bit (velocity), attributeData));
                return;
            }

            case Steinberg::Vst::Event::kNoteOffEvent:
            {
                const auto channel = getChannel (e.noteOff.channel);
                const auto key = getKey (e.noteOff.pitch);
                const auto velocity = e.noteOff.velocity;

                if (usesMidi1)
                {
                    addPacket (ump::Factory::makeNoteOffV1 (0, channel, key, denormaliseTo7Bit (velocity)));
                    return;
                }

                removePlayingNote (e.noteOff.noteId, channel, key);
                addPacket (ump::Factory::makeNoteOffV2 (0, channel, key, ump::Factory::NoteAttributeKind::none,
                                                        denormaliseTo16Bit (velocity), 0));
                return;
            }

            case Steinberg::Vst::Event::kPolyPressureEvent:
            {
                const auto channel = getChannel (e.polyPressure.channel);
                const auto key = getKey (e.polyPressure.pitch);
                const auto pressure = e.polyPressure.pressure;

                if (usesMidi1)
                    addPacket (ump::Factory::makePolyPressureV1 (0, channel, key, denormaliseTo7Bit (pressure)));
                else
                    addPacket (ump::Factory::makePolyPressureV2 (0, channel, key, denormaliseTo32Bit (pressure)));

                return;
            }

            case Steinberg::Vst::Event::kNoteExpressionValueEvent:
            {
                const auto* note = findPlayingNote (e.noteExpressionValue.noteId);

                if (usesMidi1 || note == nullptr)
                    return;

                if (const auto controller = toPerNoteController (e.noteExpressionValue, note->key))
                {
                    addPacket (ump::Factory::makeRegisteredPerNoteControllerV2 (0, note->channel, note->key,
                                                                                controller->index, controller->data));
                    keysWithControllers[getKeyIndex (note->channel, note->key)] = true;
                }

                return;
            }

            case Steinberg::Vst::Event::kDataEvent:
            {
                if (isSysExMessage (e.data))
                {
                    const ump::BytesOnGroup message { 0, Span (unalignedPointerCast<const std::byte*> (e.data.bytes),
                                                               (size_t) e.data.size) };

                    ump::Conversion::toMidi1 (message, [&] (const ump::View& packet)
                    {
                        addOrHoldPacket (result, packet, samplePosition);
                    });
                }

                return;
            }

            case Steinberg::Vst::Event::kLegacyMIDICCOutEvent:
            {
                if (const auto message = toMidiMessage (e.midiCCOut))
                {
                    ump::Conversion::toMidi1 (ump::BytesOnGroup { 0, message->asSpan() }, [&] (const ump::View& packet)
                    {
                        addOrHoldPacket (result, packet, samplePosition);
                    });
                }

                return;
            }

            // Text, chords and scales have no equivalent, and no predefined type of note expression is an integer
            case Steinberg::Vst::Event::kNoteExpressionTextEvent:
            case Steinberg::Vst::Event::kNoteExpressionIntValueEvent:
            case Steinberg::Vst::Event::kChordEvent:
            case Steinberg::Vst::Event::kScaleEvent:
            default:
                return;
        }
    }

    /*  Using the MIDI 2.0 protocol, packets wait for addPendingPackets(), so that those translated
        from MIDI 1.0 keep their place among the others.
    */
    void addOrHoldPacket (UMPBuffer& result, const ump::View& packet, int samplePosition)
    {
        if (protocol == ump::PacketProtocol::MIDI_1_0)
            result.addPacket (packet, samplePosition);
        else
            pendingPackets.addPacket (packet, samplePosition);
    }

    void addPlayingNote (Steinberg::int32 noteId, uint8_t channel, uint8_t key)
    {
        if (noteId == -1)
            return;

        removePlayingNotes ([&] (const PlayingNote& note) { return note.noteId == noteId; });

        // When there's no more room, the note that started first can no longer receive note expression
        if (numPlayingNotes == playingNotes.size())
        {
            std::move (playingNotes.begin() + 1, playingNotes.end(), playingNotes.begin());
            --numPlayingNotes;
        }

        playingNotes[numPlayingNotes++] = { noteId, channel, key };
    }

    void removePlayingNote (Steinberg::int32 noteId, uint8_t channel, uint8_t key)
    {
        // A note-off without an ID ends every note on its key
        removePlayingNotes ([&] (const PlayingNote& note)
        {
            return noteId != -1 ? note.noteId == noteId
                                : note.channel == channel && note.key == key;
        });
    }

    template <typename Predicate>
    void removePlayingNotes (Predicate&& predicate)
    {
        const auto begin = playingNotes.begin();
        const auto end = std::remove_if (begin, begin + (std::ptrdiff_t) numPlayingNotes, predicate);
        numPlayingNotes = (size_t) std::distance (begin, end);
    }

    const PlayingNote* findPlayingNote (Steinberg::int32 noteId) const
    {
        if (noteId == -1)
            return nullptr;

        const auto begin = playingNotes.begin();
        const auto end = begin + (std::ptrdiff_t) numPlayingNotes;
        const auto iter = std::find_if (begin, end, [&] (const PlayingNote& note) { return note.noteId == noteId; });

        return iter != end ? &*iter : nullptr;
    }

    static bool isReplacedInMidi2 (int controller)
    {
        switch (controller)
        {
            case 0:
            case 6:
            case 32:
            case 38:
            case 98:
            case 99:
            case 100:
            case 101:
                return true;
        }

        return false;
    }

    static std::optional<PerNoteController> toPerNoteController (const Steinberg::Vst::NoteExpressionValueEvent& e,
                                                                 uint8_t key)
    {
        const auto value = jlimit (0.0, 1.0, e.value);

        switch (e.typeId)
        {
            case Steinberg::Vst::kVolumeTypeID:      return PerNoteController { 7,  denormaliseTo32Bit (value) };
            case Steinberg::Vst::kPanTypeID:         return PerNoteController { 10, denormaliseTo32Bit (value) };
            case Steinberg::Vst::kExpressionTypeID:  return PerNoteController { 11, denormaliseTo32Bit (value) };
            case Steinberg::Vst::kBrightnessTypeID:  return PerNoteController { 74, denormaliseTo32Bit (value) };
            case Steinberg::Vst::kVibratoTypeID:     return PerNoteController { 77, denormaliseTo32Bit (value) };

            case Steinberg::Vst::kTuningTypeID:
            {
                // The tuning moves the note by up to 120 semitones either way, and Pitch 7.25 holds the
                // note's pitch in semitones, so no pitch bend sensitivity has to be assumed
                const auto pitch = std::round (((double) key + 240.0 * (value - 0.5)) * (double) (1 << 25));
                return PerNoteController { 3, clampTo32Bit (pitch) };
            }

            default:
                break;
        }

        return {};
    }

    static size_t getKeyIndex (uint8_t channel, uint8_t key) noexcept
    {
        return (size_t) channel * 128 + key;
    }

    static uint8_t getChannel (Steinberg::int16 channel) noexcept
    {
        return (uint8_t) (createSafeChannel (channel) - 1);
    }

    static uint8_t getKey (Steinberg::int16 pitch) noexcept
    {
        return (uint8_t) createSafeNote (pitch);
    }

    static uint8_t denormaliseTo7Bit (float value) noexcept
    {
        return (uint8_t) denormaliseToMidiValue (value);
    }

    static uint16_t denormaliseTo16Bit (float value) noexcept
    {
        return (uint16_t) roundToInt (jlimit (0.0f, 65535.0f, value * 65535.0f));
    }

    // NaN, which a cast to an integer leaves undefined, becomes 0
    static uint32_t clampTo32Bit (double value) noexcept
    {
        return std::isnan (value) ? 0 : (uint32_t) jlimit (0.0, max32BitValue, value);
    }

   #if JUCE_VST3_MIDI2_NOTE_ON_ATTRIBUTES
    struct NoteOnAttribute
    {
        Steinberg::int32 noteId;
        ump::Factory::NoteAttributeKind kind;
        uint16_t data;
    };

    // The attribute's type is the type ID minus the first of these, and its data is in the lower 16 bits of the value
    static constexpr Steinberg::Vst::NoteExpressionTypeID firstNoteOnAttributeTypeId = 203000;
    static constexpr Steinberg::Vst::NoteExpressionTypeID lastNoteOnAttributeTypeId  = 203255;

    /*  Finds the attributes that the host sends for the note-ons in a block before the note-ons are
        converted, as the host may send them after their note-ons. A note-on carries one attribute,
        so the last one for each note ID is used, and an attribute that arrives in a later block than
        its note-on is lost.
    */
    void collectNoteOnAttributes (Steinberg::Vst::IEventList& eventList)
    {
        numNoteOnAttributes = 0;

        if (protocol != ump::PacketProtocol::MIDI_2_0)
            return;

        const auto numEvents = eventList.getEventCount();

        for (Steinberg::int32 i = 0; i < numEvents; ++i)
        {
            Steinberg::Vst::Event e;

            if (eventList.getEvent (i, e) != Steinberg::kResultOk
                || e.type != Steinberg::Vst::Event::kNoteExpressionIntValueEvent)
                continue;

            const auto& expression = e.noteExpressionIntValue;

            // The first type ID is for a note-on without an attribute
            if (expression.noteId == -1
                || expression.typeId <= firstNoteOnAttributeTypeId
                || expression.typeId > lastNoteOnAttributeTypeId)
                continue;

            const auto kind = (uint8_t) (expression.typeId - firstNoteOnAttributeTypeId);
            const NoteOnAttribute attribute { expression.noteId,
                                              ump::Factory::NoteAttributeKind (kind),
                                              (uint16_t) (expression.value & 0xffff) };

            const auto matchesNote = [&] (const NoteOnAttribute& a) { return a.noteId == attribute.noteId; };
            const auto begin = noteOnAttributes.begin();
            const auto end = begin + (std::ptrdiff_t) numNoteOnAttributes;
            const auto iter = std::find_if (begin, end, matchesNote);

            if (iter != end)
            {
                *iter = attribute;
                continue;
            }

            // If this is hit, more note-ons in a block have attributes than there's room for, and the rest lose theirs
            jassert (numNoteOnAttributes < noteOnAttributes.size());

            if (numNoteOnAttributes < noteOnAttributes.size())
                noteOnAttributes[numNoteOnAttributes++] = attribute;
        }
    }

    const NoteOnAttribute* findNoteOnAttribute (Steinberg::int32 noteId) const
    {
        if (noteId == -1)
            return nullptr;

        const auto begin = noteOnAttributes.begin();
        const auto end = begin + (std::ptrdiff_t) numNoteOnAttributes;
        const auto iter = std::find_if (begin, end, [&] (const NoteOnAttribute& a) { return a.noteId == noteId; });

        return iter != end ? &*iter : nullptr;
    }

    std::array<NoteOnAttribute, 256> noteOnAttributes {};
    size_t numNoteOnAttributes = 0;
   #endif

    // The option flags of Per-Note Management that detach the per-note controllers from the notes
    // already on a key (D), and reset them to their defaults (S)
    static constexpr auto detachAndResetControllers = std::byte { 0x3 };

    // A SysEx7 packet adds up to 6 bytes, plus the 2 that frame a message. reset() reserves room for
    // the 2048 / 3 SysEx7 packets that fit in the VST3 wrapper's buffer of 2048 words, as each needs
    // a word for its time too, so that a block that fits in that buffer doesn't allocate
    static constexpr size_t maxNumBytesPerSysExPacket = 8;
    static constexpr size_t numSysExBytesToReserve = maxNumBytesPerSysExPacket * 2048 / 3;

    static constexpr auto max32BitValue = (double) std::numeric_limits<uint32_t>::max();

    ump::PacketProtocol protocol = ump::PacketProtocol::MIDI_1_0;
    ump::Midi1ToMidi2DefaultTranslator translator;
    UMPBuffer pendingPackets;
    std::array<PlayingNote, 256> playingNotes {};
    size_t numPlayingNotes = 0;
    std::array<bool, 16 * 128> keysWithControllers {};
    std::vector<uint8> sysExData;
};

//==============================================================================
/*  Provides very quick polling of all parameter states.

    We must iterate all parameters on each processBlock call to check whether any
    parameter value has changed. This class attempts to make this polling process
    as quick as possible.

    The indices here are of type Steinberg::int32, as they are expected to correspond
    to parameter information obtained from the IEditController. These indices may not
    match the indices of parameters returned from AudioProcessor::getParameters(), so
    be careful!
*/
class CachedParamValues
{
public:
    CachedParamValues() = default;

    explicit CachedParamValues (std::vector<Steinberg::Vst::ParamID> paramIdsIn)
        : paramIds (std::move (paramIdsIn)), floatCache (paramIds.size()) {}

    size_t size() const noexcept { return floatCache.size(); }

    Steinberg::Vst::ParamID getParamID (Steinberg::int32 index) const noexcept { return paramIds[(size_t) index]; }

    void set (Steinberg::int32 index, float value)
    {
        floatCache.setValueAndBits ((size_t) index, value, 1);
    }

    float exchangeWithoutNotifying (Steinberg::int32 index, float value)
    {
        return floatCache.exchangeValue ((size_t) index, value);
    }

    float get (Steinberg::int32 index) const noexcept { return floatCache.get ((size_t) index); }

    template <typename Callback>
    void ifSet (Callback&& callback)
    {
        floatCache.ifSet ([&] (size_t index, float value, uint32_t)
        {
            callback ((Steinberg::int32) index, value);
        });
    }

private:
    std::vector<Steinberg::Vst::ParamID> paramIds;
    FlaggedFloatCache<1> floatCache;
};

//==============================================================================
/*  Ensures that a 'restart' call only ever happens on the main thread. */
class ComponentRestarter : private AsyncUpdater
{
public:
    struct Listener
    {
        virtual ~Listener() = default;
        virtual void restartComponentOnMessageThread (int32 flags) = 0;
    };

    explicit ComponentRestarter (Listener& listenerIn)
        : listener (listenerIn) {}

    ~ComponentRestarter() noexcept override
    {
        cancelPendingUpdate();
    }

    void restart (int32 newFlags)
    {
        if (newFlags == 0)
            return;

        flags.fetch_or (newFlags);

        if (MessageManager::getInstance()->isThisTheMessageThread())
            handleAsyncUpdate();
        else
            triggerAsyncUpdate();
    }

private:
    void handleAsyncUpdate() override
    {
        listener.restartComponentOnMessageThread (flags.exchange (0));
    }

    Listener& listener;
    std::atomic<int32> flags { 0 };
};

JUCE_END_NO_SANITIZE

} // namespace juce
/** @endcond */
