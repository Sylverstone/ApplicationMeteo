#pragma once
#include <array>
#include <string>
#include "incLibGraph2.h"


using namespace LibGraph2;

class CText
{
	float m_screenWidth;
	float m_screenHeight;
	std::string m_text;
	ARGB textColor;
	float m_fontSize;

public:

	CText(std::string text, ARGB color, float fontSize, CSize screenSize) 
		: m_text{ text }, textColor{ color }, m_fontSize{ fontSize }, m_screenHeight{ screenSize.m_fHeight },
		m_screenWidth{ screenSize.m_fWidth } {};
	
	void draw(const std::array<float, 2>& pos, bool centered = false) const
	{
		ILibGraph2* pLibgraph = GetLibGraph2();
		pLibgraph->setFont("", m_fontSize, LibGraph2::font_styles::FontStyleRegular);
		pLibgraph->setSolidBrush(textColor);
		CPoint position{ pos[0],pos[1] };
		if (centered)
		{
			CRectangle rect;
			pLibgraph->getStringDimension(m_text, position, rect);
			position.m_fX = m_screenWidth / 2.f - rect.m_szSize.m_fWidth / 2.f;
		}
		pLibgraph->drawString(m_text, position);
	}

	void setText(std::string nText) { m_text = nText; }
};

