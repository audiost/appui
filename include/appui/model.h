/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <string>
#include <vector>
#include <variant>
#include <functional>
#include <algorithm>
#include <appui/utf.h>

namespace ui
{

/// Sorting order for data.
enum class SortOrder {
	/// No sorting.
	None,
	/// Sort in ascending order.
	Ascending,
	/// Sort in descending order.
	Descending
};

/// Table model notification interface for row changes.
class TableModelNotifications
{
public:
	/// Called when a row changes.
	/// @param rowIndex Row index.
	virtual void rowChanged(size_t rowIndex) = 0;
	/// Called when a row is inserted.
	/// @param rowIndex Row index.
	virtual void rowInserted(size_t rowIndex) = 0;
	/// Called when a row is deleted.
	/// @param rowIndex Row index.
	virtual void rowDeleted(size_t rowIndex) = 0;
	/// Called when the table rows change in bulk.
	/// @param keepSelection If true, the previously selected row should be
	/// selected again.
	virtual void rowsChanged(bool keepSelection = false) = 0;
    /// Called when the table model object is disposed.
    virtual void modelDisposed() = 0;
	virtual ~TableModelNotifications() = default;
};

/// The column ID can be a number or string.
using ColumnId = std::variant<int, std::string>;

/// Base table model abstract class supporting row changes and sorting.
/// The VectorModel class implements a model class for the std::vector
/// container. 
/// 
/// See the @ref tablemodel "Table Model" topic on how to 
/// implement model classes.
class TableModel
{
public:
	/// Returns the number of rows.
	virtual size_t rowCount() const = 0;
	/// Sorts the table by a column.
	/// @param columnId Column to sort by.
	/// @param order Sort order.
	/// @return True if sorting was applied.
	virtual bool sort(const ColumnId& columnId, SortOrder order) { return false; }
	/// Subscribes to table notifications, only one subscriber is supported currently.
	/// @param subscriber Notification receiver.
	void subscribe(TableModelNotifications* subscriber);
	/// Unsubscribes from table notifications.
	/// @param subscriber Notification receiver.
	void unsubscribe(TableModelNotifications* subscriber);
	/// Notifies subscribers that a row changed.
	/// @param rowIndex Row index.
	void rowChanged(size_t rowIndex);
	/// Notifies subscribers that a row was inserted.
	/// @param rowIndex Row index.
	void rowInserted(size_t rowIndex);
	/// Notifies subscribers that a row was deleted.
	/// @param rowIndex Row index.
	void rowDeleted(size_t rowIndex);
	/// Notifies subscribers that rows changed in bulk.
	void rowsChanged();
	/// Returns true if the model was modified.
	bool modified() const { return m_modified; }

	virtual ~TableModel();
private:
	TableModelNotifications* m_subscriber = nullptr;
	bool m_modified = false;
};

/// An adapter for widgets that support TableModel. Automatically subscribes
/// and unsubscribes to the model notifications.
class TableModelAdapter : private TableModelNotifications
{
public:
	/// Second-level initialization, must be called in the onInit method of the widget.
	/// @param subscriber A pointer to the notifications subscriber.
	void initialize(TableModelNotifications* subscriber);
	/// Sets the table model and subscribes to its notifications.
	/// @param model The pointer to an object that implements TableModel.
	void model(const std::shared_ptr<TableModel>& model);
	/// Returns the model or nullptr if a model is not set. 
	const std::shared_ptr<TableModel>& model() const;
	/// Forces the adapter to unsubscribe from the table model notifications and resets the
	/// adapter.
	void reset();
	/// Returns true if the adapter is set to a model.
	bool hasModel() const;
	virtual ~TableModelAdapter();
private:
	std::shared_ptr<TableModel> m_model;
	TableModelNotifications* m_subscriber = nullptr;
	void subscribe(const std::shared_ptr<TableModel>& model);

	void rowChanged(size_t rowIndex) override;
	void rowInserted(size_t rowIndex) override;
	void rowDeleted(size_t rowIndex) override;
	void rowsChanged(bool keepSelection) override;
	void modelDisposed() override;
};

/// Vector-backed table model.
template <typename T>
class VectorModel : public TableModel
{
public:
	/// Creates an empty model.
	VectorModel() = default;
	/// Creates a model initialized from the vector.
	/// @param vec Initial items.
	VectorModel(const std::vector<T>& vec) : m_items(vec) {}

	/// Creates a model by moving from the given vector.
	/// @param vec Initial items (moved from).
	VectorModel(std::vector<T>&& vec) : m_items(std::move(vec)) {}

	/// Creates a model from a list.
	/// @param vec Initial items.
	VectorModel(std::initializer_list<T> vec) : m_items(vec.begin(), vec.end()) {}

	/// Returns a reference to the element at the given position.
	/// @param pos Index.
	const T& at(size_t pos) const { return m_items.at(pos); }

	/// Returns a const reference to the element at the given position.
	/// @param pos Index.
	const T& operator[](size_t pos) const { return m_items[pos]; }

	/// Returns a const reference to the first element.
	const T& front() const { return m_items.front(); }

	/// Returns a const reference to the last element.
	const T& back() const { return m_items.back(); }

	/// Checks whether the model is empty.
	bool empty() const { return m_items.empty(); }

	/// Returns the number of elements.
	size_t size() const { return m_items.size(); }

	/// Reserves storage for at least new_cap elements.
	/// @param new_cap Minimum capacity.
	void reserve(size_t new_cap) { m_items.reserve(new_cap); }

	/// Sets a new value to the element at the specifed position.
	/// @param pos Index of the changed element.
	/// @param value The new value.
	void set(size_t pos, const T& value)
	{
		m_items.at(pos) = value;
		rowChanged(pos);
	}

	/// Clears all items (and notifies row changes).
	void clear()
	{
		if (m_items.empty()) return;
		m_items.clear();
		rowsChanged();
	}
	/// Inserts an element at pos.
	/// @param pos Insertion index.
	/// @param value Value to insert.
	void insert(size_t pos, const T& value)
	{
		m_items.insert(m_items.begin() + pos, value);
		rowInserted(pos);
	}
	/// Constructs and inserts an element at pos.
	/// @param pos Insertion index.
	/// @param args Constructor arguments.
	template<typename... Args>
	void emplace(size_t pos, Args&&... args)
	{
        m_items.emplace(m_items.begin() + pos, std::forward<Args>(args)...);
		rowInserted(pos);
	}
	/// Erases the element at pos.
	/// @param pos Erase index.
	void erase(size_t pos)
	{
		m_items.erase(m_items.begin() + pos);
		rowDeleted(pos);
	}
	/// Appends a copy of value and notifies insertion.
	/// @param value Value to append.
	void push_back(const T& value)
	{
		m_items.push_back(value);
		rowInserted(m_items.size() - 1);
	}
	/// Appends a moved value and notifies insertion.
	/// @param value Value to append (moved from).
	void push_back(T&& value)
	{
		m_items.push_back(value);
		rowInserted(m_items.size() - 1);
	}
	/// Constructs and appends an element.
	/// @param args Constructor arguments.
	template< class... Args >
	void emplace_back(Args&&... args)
	{
        m_items.push_back(args...);
		rowInserted(m_items.size() - 1);
	}
	/// Removes the last element (if any) and notifies deletion.
	void pop_back()
	{
		if (m_items.empty()) return;
		m_items.pop_back();
		rowDeleted(m_items.size());
	}

	/// Returns a mutable reference to the underlying items.
	std::vector<T>& items() { return m_items; }

	/// Moves the underlying items.
	/// @return The detached items.
	std::vector<T> detach()
	{
		std::vector<T> temp(std::move(m_items));
		rowsChanged();
		return temp;
	}

	/// Sorts the underlying items by the given column and order.
	/// @param columnId Column to sort by.
	/// @param order Sort order.
	/// @return True if sorting was performed.
	bool sort(const ColumnId& columnId, SortOrder order) override
	{
		if (m_items.empty() || !isSortable()) return false;
		if (order == SortOrder::None) return false;

		if constexpr (std::is_integral_v<T>)
		{
			if (order == SortOrder::Ascending)
				std::sort(m_items.begin(), m_items.end(), std::less<T>());
			else if (order == SortOrder::Descending)
				std::sort(m_items.begin(), m_items.end(), std::greater<T>());
		}
		else if constexpr (!std::is_same_v<T, std::string> && requires(T & t) { t < t; t > t; })
		{
			if (order == SortOrder::Ascending)
				std::sort(m_items.begin(), m_items.end(), std::less<T>());
			else if (order == SortOrder::Descending)
				std::sort(m_items.begin(), m_items.end(), std::greater<T>());
		}
		else if constexpr (!std::is_same_v<T, std::string> && requires(T & t) { t.compare(ColumnId(0), t); })
		{
			if (order == SortOrder::Ascending)
				std::sort(m_items.begin(), m_items.end(),
					[&](const T& left, const T& right) -> bool {
						int res = left.compare(columnId, right);
						return (res == 0) ? false : res < 0;
					});
			else if (order == SortOrder::Descending)
				std::sort(m_items.begin(), m_items.end(),
					[&](const T& left, const T& right) -> bool {
						int res = left.compare(columnId, right);
						return (res == 0) ? false : res > 0;
					});
		}
		else // strings
		{
			if (order == SortOrder::Ascending)
			{
				auto less = [this](const T& a, const T& b) {
					return utf::compare_nocase(getString(a), getString(b)) < 0;
					};
				std::sort(m_items.begin(), m_items.end(), less);
			}
			else if (order == SortOrder::Descending)
			{
				auto greater = [this](const T& a, const T& b) {
					return utf::compare_nocase(getString(a), getString(b)) > 0;
					};
				std::sort(m_items.begin(), m_items.end(), greater);
			}
		}
		rowsChanged();
		return true;
	}

	/// Returns the number of rows.
	virtual size_t rowCount() const override { return m_items.size(); }

protected:
	std::string getString(const T& value) const
	{
		if constexpr (std::is_same_v<T, std::string>)
			return value;
		else if constexpr (requires(T & t) { std::to_string(t); })
			return std::to_string(value);
		else if constexpr (requires(T & t) { to_string(t); })
			return to_string(value);
		else if constexpr (requires(T & t) { t.toString(); })
			return value.toString();

		return "";
	}

	bool isSortable() const
	{
		if constexpr (std::is_same_v<T, std::string>)
			return true;
		else if constexpr (requires(T & t) { std::to_string(t); })
			return true;
		else if constexpr (requires(T & t) { to_string(t); })
			return true;
		else if constexpr (requires(T & t) { t.toString(); })
			return true;
		else if constexpr (requires(T & t) { t.compare(ColumnId(0), t); })
			return true;

		return false;
	}
	std::vector<T> m_items;
};

}
