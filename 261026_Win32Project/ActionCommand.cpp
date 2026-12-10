#include "pch.h"
#include "ActionCommand.h"

void ActionCommand::Render(HDC hdc)
{
	//outline draw
	GDISelector pen(hdc, PenType::White1);
	GDISelector brush(hdc, BrushType::Hollow);
	Utils::DrawRect(hdc, GetPos(), m_outLineSize);
}
