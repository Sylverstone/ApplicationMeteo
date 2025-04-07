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

	void setText(std::string nText) { m_text = nText; }

public:

	CText(std::string text, ARGB color, float fontSize, CSize screenSize) 
		: m_text{ text }, textColor{ color }, m_fontSize{ fontSize }, m_screenHeight{ screenSize.m_fHeight },
		m_screenWidth{ screenSize.m_fWidth } {};
	
	void draw(const std::array<float, 2>& pos, bool centered = false, float widthForCenter = 0, float departX = 0) const;

	
	void operator=(std::string nText)
	{
		setText(nText);
	}
	void operator=(ARGB nARG)
	{
		textColor = nARG;
	}


};

