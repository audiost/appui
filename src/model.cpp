// Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.

#include <cassert>
#include <appui/model.h>

namespace ui
{

void TableModel::subscribe(TableModelNotifications* subscriber)
{
	assert(subscriber);
	if (subscriber)
		m_subscriber = subscriber;
}

void TableModel::unsubscribe(TableModelNotifications* subscriber)
{
	m_subscriber = nullptr;
}

void TableModel::rowChanged(size_t rowIndex)
{
	m_modified = true;
	if (m_subscriber) m_subscriber->rowChanged(rowIndex);
}

void TableModel::rowInserted(size_t rowIndex)
{
	m_modified = true;
	if (m_subscriber) m_subscriber->rowInserted(rowIndex);
}

void TableModel::rowDeleted(size_t rowIndex)
{
	m_modified = true;
	if (m_subscriber) m_subscriber->rowDeleted(rowIndex);
}

void TableModel::rowsChanged()
{
	m_modified = true;
	if (m_subscriber) m_subscriber->rowsChanged();
}

TableModel::~TableModel()
{
	if (m_subscriber)
		m_subscriber->modelDisposed();
}

//////////////////////////////////////////////////////////////////////////////
// adapter

void TableModelAdapter::initialize(TableModelNotifications* subscriber)
{
	assert(subscriber);
	assert(m_subscriber == nullptr);
	if (m_subscriber) return;
	
	m_subscriber = subscriber;
	if (m_model)
		m_model->subscribe(this);
}

void TableModelAdapter::model(const std::shared_ptr<TableModel>& model)
{
	assert(model);
	subscribe(model);
}

const std::shared_ptr<TableModel>& TableModelAdapter::model() const
{
	return m_model;
}

void TableModelAdapter::reset()
{
	if (m_model) {
		if (m_subscriber) 
			m_model->unsubscribe(this);
		m_model.reset();
	}
}

bool TableModelAdapter::hasModel() const
{
	return m_model.get();
}

TableModelAdapter::~TableModelAdapter()
{
	reset();
}

void TableModelAdapter::subscribe(const std::shared_ptr<TableModel>& model)
{
	reset();
	m_model = model;
	if (m_subscriber) {
		m_model->subscribe(this);
	}
}

void TableModelAdapter::rowChanged(size_t rowIndex)
{
	if (m_subscriber) m_subscriber->rowChanged(rowIndex);
}

void TableModelAdapter::rowInserted(size_t rowIndex)
{
	if (m_subscriber) m_subscriber->rowInserted(rowIndex);
}

void TableModelAdapter::rowDeleted(size_t rowIndex)
{
	if (m_subscriber) m_subscriber->rowDeleted(rowIndex);
}

void TableModelAdapter::rowsChanged(bool keepSelection)
{
	if (m_subscriber) m_subscriber->rowsChanged(keepSelection);
}

void TableModelAdapter::modelDisposed()
{
	reset();
	if (m_subscriber) m_subscriber->modelDisposed();
}


}