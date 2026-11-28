// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <appui/binding.h>

namespace ui
{

ChangeNotifier::~ChangeNotifier()
{
	dispose();
}

void ChangeNotifier::subscribe(void* valueId, ChangeListener* listener)
{
	if (m_isDisposing) return;
	if (!listener) return;

	auto it = m_valueIdMap.find(valueId);
	if (it != m_valueIdMap.end())
	{
		SubscriberList& list = it->second;
		list.push_front(listener);
	}
	else
	{
		m_valueIdMap[valueId] = { listener };
	}
}

void ChangeNotifier::unsubscribe(ChangeListener* listener)
{
	if (m_isDisposing) return;
	if (!listener) return;

	for (auto& item : m_valueIdMap)
	{
		SubscriberList& list = item.second;
		list.remove(listener);
	}

	std::erase_if(m_valueIdMap, [](const auto& item) {
		return item.second.empty();
	});
}

void ChangeNotifier::onChange(std::function<void()> callback)
{
	m_onChange = callback;
}

void ChangeNotifier::notify(void* valueId)
{
	if (m_isDisposing) return;

	auto iterator = m_valueIdMap.find(valueId);
	if (iterator != m_valueIdMap.end())
	{
		SubscriberList& list = iterator->second;

		for (auto* listItem : list)
			listItem->valueChangedNotify();
	}

	if (m_onChange)
		m_onChange();
}

void ChangeNotifier::notifyAll()
{
	if (m_isDisposing) return;

	for (auto& item : m_valueIdMap)
	{
		SubscriberList& list = item.second;

		for (auto* listItem : list)
			listItem->valueChangedNotify();
	}

	if (m_onChange)
		m_onChange();
}

void ChangeNotifier::dispose()
{
	m_isDisposing = true;
	for (auto& item : m_valueIdMap)
	{
		SubscriberList& list = item.second;

		for (auto* listItem : list)
			listItem->valueObjectDisposedNotify();
	}
}

}