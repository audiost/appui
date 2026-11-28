/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <string>
#include <cassert>
#include <unordered_map>
#include <forward_list>
#include <functional>
#include <memory>
#include <any>
#include <appui/inner.h>

namespace ui
{

/** Listener interface for change notifications. */
class ChangeListener {
public:
	/** The bound value has been changed. */
	virtual void valueChangedNotify() = 0;
	/** The bound object has been disposed. The listener implementation must invalidate
		all references to the bound object. */
	virtual void valueObjectDisposedNotify() = 0;
    virtual ~ChangeListener() = default;
};

class Binding
{
public:
	virtual ~Binding() = default;

	enum class Type { Unknown, Bool, UInt, Int, Float, Double, String, Enum };
	struct TypeInfo { Type type = Type::Unknown; int64_t min = 0; uint64_t max = 0; };
	virtual TypeInfo	getType() = 0;
	virtual std::string getString(int decimalPlaces = -1) = 0;
	virtual bool		setString(const std::string& str) = 0;
	virtual bool		getBool() = 0;
	virtual bool		setBool(bool value) = 0;
	virtual double		getDouble() = 0;
	virtual bool		setDouble(double val) = 0;
	virtual uint64_t	getUInt64() = 0;
	virtual bool		setUInt64(uint64_t val) = 0;
	virtual int64_t		getInt64() = 0;
	virtual bool		setInt64(int64_t val) = 0;
	virtual std::any	getNative() = 0;
	virtual bool		setNative(const std::any& val) = 0;

	virtual void init(ChangeListener* listener) = 0;

	template <typename T>
	T get(int decimalPlaces = -1)
	{
		if constexpr (std::is_same_v<T, std::string>)
			return getString(decimalPlaces);
		else if constexpr (std::is_same_v<T, bool>)
			return getBool();
		else if constexpr (std::is_same_v<T, double>)
			return getDouble();
		else if constexpr (std::is_same_v<T, int64_t>)
			return getInt64();
		else if constexpr (std::is_same_v<T, uint64_t>)
			return getUInt64();
		else if constexpr (std::is_enum_v<T>)
			return static_cast<T>(getInt64());
		return T();
	}

	template <typename T>
	bool set(const T& val)
	{
		if constexpr (std::is_same_v<T, std::string>)
			return setString(val);
		else if constexpr (std::is_same_v<T, bool>)
		{
			return setBool(val);
		}
		else if constexpr (std::is_same_v<T, double>)
		{
			return setDouble(val);
		}
		else if constexpr (std::is_same_v<T, int64_t>)
		{
			return setInt64(val);
		}
		else if constexpr (std::is_same_v<T, uint64_t>)
		{
			return setUInt64(val);
		}
		else if constexpr (std::is_enum_v<T>)
		{
			return setInt64(static_cast<int64_t>(val));
		}
		return false;
	}
};

template <typename T, auto func> struct ReturnType;
template <typename T, typename R, typename... Args, R(T::* func)(Args...)>
struct ReturnType<T, func> { using type = R; };
template <typename T, typename R, R(T::* func)>
struct ReturnType<T, func> { using type = R; };

template<typename T> struct ClassFromMemberPtr;
template<typename R, typename C, typename... Args>
struct ClassFromMemberPtr<R(C::*)(Args...)> {
	using type = C;
};
template<typename R, typename C>
struct ClassFromMemberPtr<R(C::*)> {
	using type = C;
};

/** Adds support for change notifications for data classes.
*	@see @ref binding
*/
class ChangeNotifier
{
public:
	virtual ~ChangeNotifier();

	/** Call this method to notify subscribers that the value of a class member
	*	field has been changed.
	*	@tparam Getter The pointer to a class member or method, for example &State::value
	*	or	&State::getValue(). The pointer is used here as a unique tag or id.
	* @see @ref binding
	*/
	template <auto Getter> 
	void notify()
	{
		static_assert(std::is_member_function_pointer_v<decltype(Getter)> ||
			std::is_member_object_pointer_v<decltype(Getter)>);
		using ModelT = typename ClassFromMemberPtr<decltype(Getter)>::type;
		notify((void*)&(static_cast<ModelT*>(this)->*Getter));
	}

	/** Calls a callback function if a class member field has been changed by a widget or other
		application code.
	 * @param func A callback function.
	 */
	void onChange(std::function<void()> func);

	/** Notifies all subscribers that values of fields have been changed.*/
	void notifyAll();
protected:

	/** Subscribes to change notifications for a class member variable.
	 * @param memberPtr The pointer to a class member, for example &State::value.
	 * @param listener The pointer to a listener that will receive notifications.
	 */
	void subscribe(void* memberPtr, ChangeListener* listener);
	/** Unsubscribes from change notifications.
	 * @param listener The pointer to a listener that receives notifications.
	 */
	void unsubscribe(ChangeListener* listener);
private:
	void notify(void* valueId);
	void dispose();

	using SubscriberList = std::forward_list<ChangeListener*>;
	std::unordered_map<void*, SubscriberList> m_valueIdMap;
	bool m_isDisposing = false;
	std::function<void()> m_onChange;
	template <auto GetPtr, auto SetPtr> friend class ValueBinding;
};

template <auto Getter, auto Setter = nullptr>
class ValueBinding : public Binding
{
	static_assert(std::is_member_function_pointer_v<decltype(Getter)> ||
		std::is_member_object_pointer_v<decltype(Getter)> ||
		std::is_member_function_pointer_v<decltype(Setter)> ||
		std::is_member_object_pointer_v<decltype(Setter)>,
		"A member object or function pointer is reguired.");
	using ModelT = typename ClassFromMemberPtr<decltype(Getter)>::type;
public:
	using type = typename ReturnType<ModelT, Getter>::type;

	ValueBinding(ModelT* modelPtr) : m_modelPtr(modelPtr) {
		assert(modelPtr);
	}

	void init(ChangeListener* listener) override
	{
		assert(listener);
		assert(m_valueListener == nullptr);

		subscribeInternal(listener);
		m_valueListener = listener;
	}

	virtual ~ValueBinding()
	{
		unsubscribeInternal();
	}

	bool empty() { return m_modelPtr == nullptr; }
private:
	ModelT* m_modelPtr;
	ChangeListener* m_valueListener = nullptr;

	type getter()
	{
		if (empty()) return type();

		if constexpr (std::is_member_function_pointer_v<decltype(Getter)>)
			return (m_modelPtr->*Getter)();
		else if constexpr (std::is_member_object_pointer_v<decltype(Getter)>)
			return (m_modelPtr->*Getter);

		return type();
	}

	bool setter(const type& val)
	{
		if (empty()) return false;

		if constexpr (Setter != nullptr && std::is_member_function_pointer_v<decltype(Setter)>)
			// bind() setter method must return a bool value (true on success)
			return (m_modelPtr->*Setter)(val);
		else if constexpr (std::is_member_object_pointer_v<decltype(Getter)>) {
			(m_modelPtr->*Getter) = val;
			if constexpr (std::is_base_of_v<ChangeNotifier, ModelT>)
                m_modelPtr->template notify<Getter>();
			return true;
		}
		return false;
	}

	void    subscribeInternal(ChangeListener* listener)
	{
		if constexpr (std::is_base_of_v<ChangeNotifier, ModelT>)
		{
			if (!empty())
				m_modelPtr->subscribe((void*)&(m_modelPtr->*Getter), listener);
		}
	}

	void unsubscribeInternal()
	{
		if constexpr (std::is_base_of_v<ChangeNotifier, ModelT>)
		{
			if (!empty() && m_valueListener)
				m_modelPtr->unsubscribe(m_valueListener);
		}
	}

	// Binding
	TypeInfo getType() override
	{
		TypeInfo info;

		if constexpr (std::is_same_v<type, float>)
			info.type = Type::Float;
		if constexpr (std::is_same_v<type, double>)
			info.type = Type::Double;
		else if constexpr (std::is_same_v<type, std::string>)
			info.type = Type::String;
		else if constexpr (std::is_same_v<type, bool>)
			info.type = Type::Bool;
		else if constexpr (std::is_enum_v<type>)
			info.type = Type::Enum;
		else if constexpr (std::is_signed_v<type>)
		{
			info.type = Type::Int;
			info.min = (int64_t)std::numeric_limits<type>::min();
			info.max = (uint64_t)std::numeric_limits<type>::max();
		}
		else if constexpr (std::is_unsigned_v<type>)
		{
			info.type = Type::UInt;
			info.min = (int64_t)0;
			info.max = (uint64_t)std::numeric_limits<type>::max();
		}
		return info;
	}

	std::string getString(int decimalPlaces = -1) override
	{
		if constexpr(std::is_same_v<type, float>)
			return inner::floatToFullMantissa(static_cast<float>(getter()), decimalPlaces);
		if constexpr (std::is_same_v<type, double>)
			return inner::doubleToFullMantissa(static_cast<double>(getter()), decimalPlaces);
		else if constexpr (std::is_same_v<type, std::string>)
			return getter();
		else if constexpr (std::is_same_v<type, bool>)
			return getter() ? "1" : "0";
		else if constexpr (std::is_integral_v<type>)
			return std::to_string(getter());
		else if constexpr (std::is_enum_v<type>)
			return std::to_string(static_cast<int>(getter()));
		return std::string();
	}

	bool		setString(const std::string& str) override
	{
		if constexpr (std::is_floating_point_v<type>)
		{
			try { return setter(static_cast<type>(std::stod(str))); }
			catch (const std::exception&) {}
		}
		else if constexpr (std::is_same_v<type, std::string>)
			return setter(str);
		else if constexpr (std::is_same_v<type, bool>)
			return setter(str == "1");
		else if constexpr (std::is_signed_v<type> || std::is_enum_v<type>)
		{
			try { return setter(static_cast<type>(std::stoll(str))); }
			catch (const std::exception&) {}
		}
		else if constexpr (std::is_integral_v<type>)
		{
			try { return setter(static_cast<type>(std::stoull(str))); }
			catch (const std::exception&) {}
		}

		return false;
	}

	bool		getBool() override
	{
		if constexpr (std::is_same_v<type, std::string>)
			return getter() == "1";
		else if constexpr (std::is_integral_v<type>)
			return static_cast<bool>(getter());
		else if constexpr (std::is_floating_point_v<type>)
			return static_cast<bool>(getter());
		return false;
	}

	bool		setBool(bool val) override
	{
		if constexpr (std::is_same_v<type, std::string>)
			return setter(val ? "1" : "0");
		else if constexpr (std::is_integral_v<type>)
			return setter(static_cast<type>(val));
		else if constexpr (std::is_floating_point_v<type>)
			return setter(static_cast<type>(val));
		return false;
	}

	double		getDouble() override
	{
		if constexpr (std::is_same_v<type, std::string>)
		{
			try { return static_cast<double>(std::stod(getter())); }
			catch (const std::exception&) {}
			return 0;
		}
		else if constexpr (std::is_integral_v<type>)
			return static_cast<double>(getter());
		else if constexpr (std::is_floating_point_v<type>)
			return static_cast<double>(getter());

		return 0;
	}

	bool		setDouble(double val) override
	{
		if constexpr (std::is_same_v<type, std::string>)
			return setter(inner::doubleToFullMantissa(val));
		else if constexpr (std::is_integral_v<type>)
			return setter(static_cast<type>(val));
		else if constexpr (std::is_floating_point_v<type>)
			return setter(static_cast<type>(val));
		return false;
	}

	uint64_t	getUInt64() override
	{
		if constexpr (std::is_same_v<type, std::string>)
		{
			try { return std::stoull(getter()); }
			catch (const std::exception&) {}
			return 0;
		}
		else if constexpr (std::is_integral_v<type> || std::is_enum_v<type>)
			return static_cast<uint64_t>(getter());

		return 0;
	}

	bool		setUInt64(uint64_t val) override
	{
		if constexpr (std::is_same_v<type, std::string>)
			return setter(std::to_string(val));
		else if constexpr (std::is_integral_v<type> || std::is_enum_v<type>)
			return setter(static_cast<type>(val));
		return false;
	}

	int64_t	getInt64() override
	{
		if constexpr (std::is_same_v<type, std::string>)
		{
			try { return std::stoll(getter()); }
			catch (const std::exception&) {}
			return 0;
		}
		else if constexpr (std::is_integral_v<type> || std::is_enum_v<type>)
			return static_cast<int64_t>(getter());

		return 0;
	}

	bool		setInt64(int64_t val) override
	{
		if constexpr (std::is_same_v<type, std::string>)
			return setter(std::to_string(val));
		else if constexpr (std::is_integral_v<type> || std::is_enum_v<type>)
			return setter(static_cast<type>(val));
		return false;
	}

	std::any	getNative() override
	{
		return std::any(getter());
	}

	bool		setNative(const std::any& val) override
	{
		type native = std::any_cast<type>(val);
		return setter(native);
	}

	ValueBinding() = delete;
	ValueBinding(const ValueBinding&) = delete;
};


/** Allows a widget to be bound to a data value. 
 * @tparam ClassT The widget class.
 * @tparam ValueT The type of values the widget can be bound to.
 * @tparam use_ValueT_only Use only the specified ValueT. If false, 
			binding will involve type conversion.
 * @see @ref binding */
template <typename ClassT, typename ValueT, bool use_ValueT_only = false>
class Bindable : public ChangeListener
{
public:
	Bindable() : m_value() {}

	/** Binds the widget to a data object.
	 * @tparam Getter The pointer to a class member field or method, for example &State::value.
	 * @tparam Setter (optional) The pointer to a class member field or method, for example &State::setValue.
	 *			If Setter is a method, it must return a boolean value: true means that the field
	 *			has been changed successfully (can be used for additional validation).
	 * @param object The pointer to a data object that contains the Getter and Setter.
	 * @see @ref binding
	 */
	template <auto Getter, auto Setter = nullptr, typename ObjectT>
	ClassT& bind(ObjectT* object)
	{
		static_assert(std::is_member_function_pointer_v<decltype(Getter)> ||
			std::is_member_object_pointer_v<decltype(Getter)>, "Pointer to a member object or function is required.");
		static_assert(use_ValueT_only ? std::is_same_v<typename ValueBinding<Getter, Setter>::type, ValueT> : true,
			"This widget can be bound to variables of the <typename ValueT> type only.");
		using  gtype = typename ValueBinding<Getter, Setter>::type;
		static_assert(std::is_same_v<gtype, std::string> || 
			std::is_same_v<gtype, bool> ||
			std::is_arithmetic_v<gtype> ||
			inner::isEnumeration<gtype>() ||
			std::is_same_v<gtype, ValueT>,
			"Incompatible Getter type.");

		removeBinding();

		m_isNativeType = std::is_same_v<gtype, ValueT>;

		std::unique_ptr<ValueBinding<Getter, Setter>> valBind =
			std::make_unique<ValueBinding<Getter, Setter>>(object);

		m_binding = std::unique_ptr<Binding>(valBind.release());

		if (m_isHeapObject)
			initBinding();

		return *static_cast<ClassT*>(this);
	}

	/** Detaches the widget from the data object. */
	void removeBinding()
	{
		if (m_binding) {
			syncValue();
			onUnbound();
			m_binding.reset();
		}
	}

protected:
	/** The widget has been bound to a variable. */
	virtual void onBoundToValue(const Binding::TypeInfo& type) {}
	/** The widget has been detached from the variable. */
	virtual void onUnbound() {}
	/** Implement this method to receive notifications about changes in the variable the widget is
	bound to. */
	virtual void onBoundValueChange() = 0;
	/** Returns true if the widget is bound to a variable. */
	virtual bool isBoundToValue() { return m_binding != nullptr; }
	/** Call this method once to initialize binding, typically in Widget::onInit(). */
	void initBinding()
	{
		m_isHeapObject = true;
		if (m_binding) {
			m_binding->init(this);
			onBoundToValue(m_binding->getType());
			onBoundValueChange();
		}
	}

	/** Gets the value of the variable the widget is bound to.
	 * @param decimalPlaces If the variable type is float or double, specifies the 
	 desired number of decimal places for string conversions.
	 */
	ValueT getBoundValue(int decimalPlaces = -1)
	{
		if (m_binding)
		{
			if (m_isNativeType)
			{
				std::any native = m_binding->getNative();
				return any_cast<ValueT>(native);
			}
			else
				return m_binding->get<ValueT>(decimalPlaces);
		}
		else
			return m_value;
	}

	/** Returns the value of the variable the widget is bound to without conversion. 
	The caller must know the type of the variable to access it.*/
	std::any nativeValue()
	{
		if (m_binding)
			return m_binding->getNative();

		return std::any(getBoundValue());
	}

	/** Sets the value of the variable the widget is bound to.
	 * @param value The new value.
	 * @return Returns true is the value has been set successfully.
	 */
	bool setBoundValue(const ValueT& value)
	{
		SetBoundActive sb(this);

        if constexpr (inner::TypeHasEqual<ValueT>) { 
            if (value == getBoundValue()) return true;
		}

		if (m_binding)
		{
			if (m_isNativeType)
				return m_binding->setNative(value);
			else
				return m_binding->set<ValueT>(value);
		}

		m_value = value;
		return true;
	}
	
private:
	std::unique_ptr<Binding> m_binding;
	ValueT	m_value;
	bool	m_isNativeType = false;
	bool	m_isSetBoundActive = false;
	bool	m_isHeapObject = false;
	void valueChangedNotify() override
	{
		if (!m_isSetBoundActive)
			onBoundValueChange();
	}

	void valueObjectDisposedNotify() override
	{
		removeBinding();
	}

	void syncValue()
	{
		if (!m_binding) return;
		m_value = getBoundValue();
	}

	struct SetBoundActive
	{
		Bindable* bindable;
		SetBoundActive(Bindable* b) { bindable = b; bindable->m_isSetBoundActive = true; }
		~SetBoundActive() { bindable->m_isSetBoundActive = false; }
	};
};


}
