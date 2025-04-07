#pragma once

#include <array>
#include <string>
#include "incLibGraph2.h"

using namespace LibGraph2;

class CBatton
{
	ARGB m_color = MakeARGB(255, 0, 0, 255);
	CSize m_size;
	bool negatif = false;
	float m_temp;

public:
	CBatton(ARGB color, float temp, float maxTemp) : m_color{ color }, m_temp{ temp }
	{
		//250 est la taille maximum d'un batton, cette taille est atteint quand la température du batton est de maxTemp
		float hauteur = 250 * m_temp / maxTemp;

		//quand la hauteur est négative, elle est remise positif et negatif passe a true
		if (hauteur < 0)
		{
			hauteur = -hauteur;
			negatif = true;
		}
			
		m_size = CSize{ 20,hauteur };
		
	}
};

