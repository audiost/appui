/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <appui/widget.h>

namespace ui
{

/// SplitView widget with resizable left and right panes.
/// @copydetails splitview
class SplitView : public CustomWidget<SplitView, Widget>
{
	using super = CustomWidget<SplitView, Widget>;
public:
	/// Constructs a SplitView with the given orientation.
	/// @param orientation SplitView orientation.
	SplitView(Orientation orientation);
	/// Sets the handle width.
	/// @param width Handle width.
	SplitView& handleWidth(float width);
	/// Sets the left or top pane widget and optional default size.
	/// @param pane Left or top pane widget.
	/// @param defaultSize Pane default size.
	SplitView& pane1(rc<Widget> pane, float defaultSize = 0.f);
	/// Sets the right or bottom pane widget and optional default size.
	/// @param pane Right or bottom pane widget.
	/// @param defaultSize Pane default size.
	SplitView& pane2(rc<Widget> pane, float defaultSize = 0.f);
	/// Sets the minimum pane size.
	/// @param size Minimum pane size.
	SplitView& minPaneSize(float size);
	UIWIDGET(SplitView)
protected:
	size_t childCount() const override; 
	rc<Widget> child(size_t index) override;
	void renderContent(ui::Graphics& g, const Size& contentSize) override;
	Size desiredContentSize(TextInfo& info, const LayoutArgs& args) override;
	void onMouseMove(MouseEvent& e) override;
	void onMouseDown(MouseEvent& e) override;
	void onDragMove(const DragEvent& e) override;
	void onResize() override;
private:
	void applyStyle(const SplitViewStyle& style);
	void setPane(rc<Widget>& dest, const rc<Widget>& src, short pane, float defaultSize);
	void initMinSize();
	void layoutAll();
	Rect calcHandleRect();
	float calcRange();
	void updateHandlePos();
	float minimalSize();
	Size calcContentSize();
	bool isHorizontal() { return m_orientation == Orientation::Horizontal; }
	Orientation m_orientation = Orientation::Horizontal;
	float m_handleWidth = 6, m_mainSize = 0;
	float m_handlePos = -1, m_startHandlePos;
	short m_mainPane = 0;
	float m_minPaneSize = 10;
	Rect m_handle;
	rc<Widget> m_pane1, m_pane2;
};


}
