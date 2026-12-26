#pragma once

// wxl::ThemeBrush -- one of the framework's own brushes, replaced for one
// element and everything under it.
//
// What a control looks like while something is happening to it -- the pointer
// is over it, it is pressed, it is disabled -- is its template's business,
// and the template does not read the properties the application set. For the
// duration of the state it puts a brush of its own in place of Background,
// and it finds that brush *by name*, in the theme's dictionary. So a key
// painted almost black turns pale grey under the pointer whatever its
// Background says: the name resolved to the theme's brush and not to ours.
//
// This is the name resolving to ours. A resource written on an element is
// found before the theme's own by the templates of that element and of
// everything under it -- what the framework calls lightweight styling. The
// states stay the framework's to drive; only the colour becomes the
// application's.
//
//     Button {
//         background = face,
//         ThemeBrush {themeKey.button.BackgroundPointerOver, litFace},
//         ThemeBrush {themeKey.button.BackgroundPressed, dimFace},
//     }
//
// The names are the framework's, spelled the way it spells them --
// `ButtonBackgroundPointerOver`, `TextControlBorderBrushFocused` -- and
// which of them exist belongs to the version of the framework the application
// runs against; they are documented under "lightweight styling". The names of
// the button's states are kept boxed in `themeKey` (ThemeKey.h), and a name
// that is not among them is still written as itself. A name nothing ever looks
// up is a brush that does nothing, not an error.
//
// Which element to write it on is a choice with a cost either way. On a
// common ancestor one dictionary serves every control under it, and they all
// get the same colour; on the control itself each gets its own, which is what
// a keypad of three kinds of key needs.

#include "core.h"
#include <wxl/Microsoft.UI.Xaml.Media.h>
#include <wxl/Microsoft.UI.Xaml.h>
#include "impl/member.h"
#include "hstring_param.h"
#include "Box.h"
#include "ThemeKey.h"

namespace wxl {

class ThemeBrush
{
public:
    ThemeBrush(hstring_param const& key, Brush brush)
        : key_{boxValue(key)}, brush_{std::move(brush)} {}

    ThemeBrush(ThemeKey const& key, Brush brush) : key_{key.objKey()}, brush_{std::move(brush)} {}

    ThemeBrush(hstring_param const& key, Color color) : ThemeBrush{key, SolidColorBrush{color}} {}

    ThemeBrush(ThemeKey const& key, Color color) : ThemeBrush{key, SolidColorBrush{color}} {}

    template <typename Obj>
        requires std::derived_from<Obj, FrameworkElement>
    void operator()(Obj const& object) const {
        apply(object);
    }

private:
    // The winrt side, in ThemeBrush.cpp: the dictionary is reached through
    // the projection, which no public header may name. A member rather than
    // a free function next door -- there is a class here that owns the
    // operation, and the two fields it needs are its own.
    void apply(FrameworkElement const& element) const;

    // The name, boxed here rather than on every apply: this is written in the
    // braces of a description, and a description outlives the expression that
    // built it -- a preset is worn long after. For a ThemeKey it is the very
    // object the key keeps, so all the brushes under one name share it.
    Object key_;

    Brush brush_;
};

namespace impl {

// A description token like any other, so the comma between two of them is
// the deleted one -- see impl/member.h.
template <>
inline constexpr bool describes<ThemeBrush> = true;

}  // namespace impl

}  // namespace wxl
