/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <appui/geometry.h>

namespace ui {

/// Index representing no selection.
const size_t NoSelection = (size_t)-1;

///  Indicates whether or not to raise event handlers
enum class Notify { Yes, No };

/** Specifies the orientation of the widget's main axis. */
enum class Orientation
{
	Horizontal, ///< Horizontal orientation.
	Vertical	///< Vertical orientation.
};

/** Specifies the visibility of a widget. */
enum class Visibility
{
	Visible,	///< The widget is visible.
	Hidden,		///< The widget is not visible, but retains its size. 
	Collapsed	///< The widget is invisible.
};

/// Represents layout arguments. Typically, only the LayoutArgs::available
/// argument is used when a common widget is implemented. The other arguments
/// are for layout widgets.
struct LayoutArgs
{
	/// The size in pixels available for the widget.
	Size available;
	/// Limit the width available to children whose width is set to	@ref Dim::Expand.
	bool limitChildWidth = false;
	/// Limit the height available to children whose width is set to @ref Dim::Expand.
	bool limitChildHeight = false;

	/// Creates layout arguments with the specified available size.
	/// @param available The size in pixels available for the widget.
	explicit LayoutArgs(const Size& available) : available(available) {}

	/// Creates layout arguments with the specified available width/height.
	/// @param availableWidth The width in pixels.
	/// @param availableHeight The height in pixels.
	explicit LayoutArgs(float availableWidth, float availableHeight) :
		available(Size(availableWidth, availableHeight)) {}

	/// Creates layout arguments.
	/// @param available The size in pixels available for the widget.
	/// @param limitChildWidth Limit child expansion by width.
	/// @param limitChildHeight Limit child expansion by height.
	LayoutArgs(const Size& available, bool limitChildWidth, bool limitChildHeight)
		: available(available), limitChildWidth(limitChildWidth),
		limitChildHeight(limitChildHeight) {}

	/// Returns layout arguments with the new available size and the same other parameters.
	/// @param available The size in pixels available for the widget.
	LayoutArgs with(const Size& available) const {
		return LayoutArgs{ available, limitChildWidth, limitChildHeight };
	}

	/// Returns layout arguments with the new available size and the same other parameters.
	/// @param availableWidth The width in pixels.
	/// @param availableHeight The height in pixels.
	LayoutArgs with(float availableWidth, float availableHeight) const {
		return { Size(availableWidth, availableHeight), limitChildWidth, limitChildHeight };
	}
};

}