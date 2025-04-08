#pragma once

#include "incLibGraph2.h"
#include "CObjetGraphique.h"

using namespace LibGraph2;

class CThermometre 
: public CObjetGraphique
{
public:
	CThermometre(float tempMoy, float tempMax,float x = 900.f,float y = 50.f);
	
	//getters
	float getMoy() const { return m_tempMoy; }
	float getHauteur() const { return m_hauteurJauge; }

	void draw() const override;
	void interact(float x, float y) {}

	void setTempMoy(float nTempMoy)
	{
		m_tempMoy = nTempMoy;
	}

	void setTempMax(float nTempMax)
	{
		m_tempMax = nTempMax;
		calculHauteur();
	}

private:

	void calculHauteur()
	{
		m_hauteurJauge = (m_tempMoy * 130.f) / m_tempMax;
	}

	float m_tempMoy;
	float m_hauteurJauge;
	float m_tempMax;

	//rectangles à afficher
	
};

