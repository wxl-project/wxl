#pragma once

// wxl::themeKey -- the names of the framework's own brushes, as keys boxed
// once and shared by every ThemeBrush that replaces a brush under one.
//
// A control's template finds the brush of a visual state by name, in the
// theme's dictionary (ThemeBrush.h tells why). The names are the framework's,
// spelled the way it spells them: `ButtonBackgroundPointerOver`,
// `TextControlBorderBrushFocused`. The keys are grouped by the control whose
// template looks them up:
//
//     Button {
//         background = face,
//         ThemeBrush {themeKey.button.BackgroundPointerOver, litFace},
//         ThemeBrush {themeKey.button.BackgroundPressed, dimFace},
//     }
//
// A name that is not among these is still written as itself,
// `ThemeBrush {u"TextControlBorderBrushFocused", litFace}`: the list is a
// convenience, not a filter, and a name nothing ever looks up is a brush that
// does nothing, not an error.
//
// The boxed strings are released by the cleanup at the end of wxl's entry
// point, after the application's Teardown handler (impl/Disposer.h).

#include "core.h"
#include "Object.h"

namespace wxl {

// One name of a framework brush, and the object that name is boxed into.
// The instances belong to the module: wxl names them in themeKey, and
// ThemeBrush copies the boxed object from the key it is given.
class ThemeKey : core::noncopyable
{
public:
    class Impl;

    explicit ThemeKey(Impl* impl) noexcept : impl_{impl} {}

    // The name as the object a resource dictionary takes as a key: boxed on
    // the first call, and the same object for every later one.
    const Object& objKey() const;

private:
    Impl* impl_;
};

// The names the Button template looks up in the theme's dictionary.
struct ButtonThemeKeys {
    static ThemeKey BackgroundPointerOver;
    static ThemeKey BackgroundPressed;
    static ThemeKey ForegroundPointerOver;
    static ThemeKey ForegroundPressed;
    static ThemeKey BorderBrushPointerOver;
    static ThemeKey BorderBrushPressed;
};

struct ThemeKeys {
    inline constexpr static ButtonThemeKeys button{};
};

inline constexpr ThemeKeys themeKey{};

}  // namespace wxl
