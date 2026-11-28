/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once

namespace ui {

/// Contains information about an embedded resource.
/// See @ref resources for details.
struct BinRes final {
	BinRes() {}
	constexpr BinRes(const unsigned char* data, int size) : m_data(data), m_size(size) {}
	/// Returns true if the resource is not initialized.
	bool empty() const { return m_data == nullptr; }
	const unsigned char* data() const { return m_data; }
	int size() const { return m_size; }
private:
	const unsigned char* m_data = nullptr;
	int m_size = 0;
};

/// Returns the AppUI logo.
const BinRes& logo();

}