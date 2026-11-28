/*
 * Copyright (c) 2025 AudioST. Dual-licensed under GNU LGPL v3.0 or AppUI Commercial License.
 */

#pragma once
#include <string>
#include <appui/system.h>

std::string globalGetString(ui::StringId id)
{
	switch (id)
	{
	case ui::StringId::Ok: return "OK";
	case ui::StringId::Cancel: return "Cancel";
	case ui::StringId::Cancelling: return "Cancelling...";
	case ui::StringId::Yes: return "Yes";
	case ui::StringId::No: return "No";
	case ui::StringId::Retry: return "Retry";
	case ui::StringId::Continue: return "Continue";
	case ui::StringId::Open: return "Open";
	case ui::StringId::OpenFile: return "Open File";
	case ui::StringId::Save: return "Save";
	case ui::StringId::SaveFileAs: return "Save File As";
	case ui::StringId::OverwriteFile: return "The file already exists.\nDo you want to replace it?";
	case ui::StringId::FileNotFound: return "File not found";
	case ui::StringId::PathNotFound: return "Path not found";
	case ui::StringId::SelectDirectory: return "Select Directory";
	case ui::StringId::Select: return "Select";
	case ui::StringId::Copy: return "Copy";
	case ui::StringId::Paste: return "Paste";
	default: return "";
	}
}