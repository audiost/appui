/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <cassert>
#include <stdexcept>

namespace ui
{

/** Provides information about UI errors. */
class ui_error : public std::runtime_error
{
public:
    using std::runtime_error::runtime_error;
};

/** Implements reference counting for widgets. The methods of this class
	can be accessed only through a @ref rc smart pointer instance.*/
class RCObject
{
public:
	virtual ~RCObject() = default;
private:
	int m_refCount = 0;
	template<typename T> friend class rc;

	void addRef() { 
		m_refCount++; 
	}

	void release() { 
		if (--m_refCount == 0) 
			delete this; 
	}
};

class Widget;

/** Implements smart pointer functionality for widgets. 
	It is similar to std::shared_ptr, except that reference counting is
	implemented by widgets themselves in the @ref RCObject base class. */
template<class RCObjectBased>
class rc
{
	RCObjectBased* m_ptr = nullptr;
public:
	rc() {}
	rc(std::nullptr_t) {}
	rc(RCObjectBased* p) 
	{
		if (p) {
			m_ptr = p;
			addRef();
		}
	}
	rc(const rc& other) noexcept
	{
		m_ptr = other.m_ptr;
		addRef();
	}
	rc(rc&& other) noexcept
	{
		m_ptr = other.m_ptr;
		other.m_ptr = nullptr;
	}
	RCObjectBased* operator->() const noexcept
	{
		return m_ptr;
	}
	operator RCObjectBased* () const noexcept
	{
		return m_ptr;
	}
	operator rc<ui::Widget>() const noexcept
	{
		return rc<Widget>(m_ptr);
	}
	rc& operator=(std::nullptr_t)
	{
		release();
		return *this;
	}
	rc& operator=(const rc& other)
	{
		if (m_ptr != other.m_ptr)
		{
			rc copy{ other };
			swap(*this, copy);
		}
		return *this;
	}

	rc& operator=(rc&& other) noexcept
	{
		if (m_ptr != other.m_ptr)
		{
			release();
			m_ptr = other.m_ptr;
			other.m_ptr = nullptr;
		}
		return *this;
	}
	operator bool() const
	{
		return m_ptr != nullptr;
	}

	bool operator==(const rc& sp) const
	{
		return (m_ptr == sp.m_ptr);
	}

	bool operator!=(const rc& sp) const
	{
		return (m_ptr != sp.m_ptr);
	}

	bool operator==(RCObjectBased* p) const
	{
		return (m_ptr == p);
	}

	bool operator!=(RCObjectBased* p) const
	{
		return (m_ptr != p);
	}

	/// Releases the ownership of the managed object, if any.
	void reset() noexcept { release(); }
	
	/** Helper method, calls static_cast internally. */
	template<typename T>
	rc<T> st_cast() const {
		return static_cast<T*>(m_ptr);
	}

	/** Helper method, calls dynamic_cast internally. The return value can be nullptr,
	if dynamic_cast cannot cast to the specified type.*/
	template<typename T>
	rc<T> dyn_cast() const {
		return dynamic_cast<T*>(m_ptr);
	}

	~rc()
	{
		release();
	}
private:
	void addRef()
	{
		if (m_ptr)
			m_ptr->addRef();
	}
	void release()
	{
		if (m_ptr) {
			m_ptr->release();
			m_ptr = nullptr;
		}
	}
	friend	void swap(rc& left, rc& right)
	{
		RCObjectBased* tmp = left.m_ptr;
		left.m_ptr = right.m_ptr;
		right.m_ptr = tmp;
	}
};


}
