#pragma once

#include <string>
#include "incLibGraph2.h"
#include "CObjetGraphique.h"
#include "Text.h"

using namespace LibGraph2;

class CThermometre 
: public CObjetGraphique
{
public:
	CThermometre(float tempMoy, float tempMax,float x = 900.f,float y = 50.f, std::string m_strTitre = "Thermo");
	
	//GETTERS
	float getMoy() const { return m_tempMoy; }
	float getHauteur() const { return m_hauteurJauge; }

	//SETTERS
	void setTempMoy(float nTempMoy)
	{
		m_tempMoy = nTempMoy;
		calculHauteur();
	}

	void setTempMax(float nTempMax)
	{
		m_tempMax = nTempMax;
		calculHauteur();
	}

	void draw() const override;
	//pas d'interaction donc on laisse vide
	void interact(float x, float y) {}

private:

	void calculHauteur()
	{
		m_hauteurJauge = (m_tempMoy * 130.f) / m_tempMax;
	}

	float m_tempMoy;
	float m_hauteurJauge;
	float m_tempMax;
	CText m_TTitre{ "",MakeARGB(255,255,255,255),13,CSize{0,0} };
	//rectangles à afficher	
};

