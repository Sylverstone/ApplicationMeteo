#pragma once

#include "incLibGraph2.h"

using namespace LibGraph2;

class CThermometre
{
public:
	CThermometre(float tempMoy, float tempMax);
	
	//getters
	float getMoy() const { return m_tempMoy; }
	float getHauteur() const { return m_hauteurJauge; }

	void afficher();
private:
	float m_tempMoy;
	float m_hauteurJauge;

	//rectangles à afficher
	CRectangle rectExterieur{ CPoint{ 900.0f,50.0f }, CSize{ 150.0f, 250.0f } };//en gris
	CRectangle rectInterieur{ CPoint{ 950.0f,100.0f }, CSize{ 50.0f, 150.0f } };//en blanc
	CRectangle Jauge{ CPoint{ 950.0f, 230.0f - m_hauteurJauge }, CSize{ 50.0f, m_hauteurJauge } };//en rouge
	CRectangle Cercle{ CPoint{ 940.0f, 220.0f }, CSize{ 70.0f, 70.0f } };//en rouge
};

