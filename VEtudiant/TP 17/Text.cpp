#include "Text.h"

void CText::draw(const std::array<float, 2>& pos, bool centered, float widthForCenter, float departX) const
{
	ILibGraph2* pLibgraph = GetLibGraph2();
	pLibgraph->setFont("", m_fontSize, LibGraph2::font_styles::FontStyleRegular);
	pLibgraph->setSolidBrush(textColor);
	CPoint position{ pos[0],pos[1] };
	CRectangle rect;
	pLibgraph->getStringDimension(m_text, position, rect);
	if (centered && m_screenWidth != 0 && m_screenHeight != 0 && widthForCenter == 0)
	{

		position.m_fX = m_screenWidth / 2.f - rect.m_szSize.m_fWidth / 2.f;
	}
	else if (centered)
	{
		position.m_fX = departX + widthForCenter / 2.f - rect.m_szSize.m_fWidth / 2.f;
	}
	pLibgraph->drawString(m_text, position);
}
