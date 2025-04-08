#include "Thermometre.h"

#include <string>
#include <sstream>
#include <iomanip>
#include "Text.h"

CThermometre::CThermometre(float tempMoy, float tempMax, float x, float y,std::string title) {
	m_tempMoy = tempMoy;
	this->m_fWidth = 150.f;
	this->m_fHeight = 250.f;
	this->m_x = x;
	this->m_y = y;
	priorite = 5;
	setTempMax(tempMax);
	m_TTitre = title;
}

void CThermometre::draw() const {
	ILibGraph2* pLibgraph = GetLibGraph2();	

	CRectangle rectExterieur{ CPoint{ m_x,m_y }, CSize{ m_fWidth, m_fHeight } };//en gris
	CRectangle rectInterieur{ CPoint{ m_x + 50.f,m_y + 50.f }, CSize{ 50.f,150.f } };//en blanc
	CRectangle Jauge{ CPoint{ m_x + 50.f, m_y + 180.f - m_hauteurJauge }, CSize{ 50.f, m_hauteurJauge } };//en rouge
	CRectangle Cercle{ CPoint{ m_x + 40.f, m_y + 170.f}, CSize{ 70.f,70.f } };//en rouge

	pLibgraph->setSolidBrush(MakeARGB(255, 180, 180, 180));//en gris
	pLibgraph->drawEllipse(rectExterieur);

	pLibgraph->setSolidBrush(MakeARGB(255, 255, 255, 255));//en blanc
	pLibgraph->drawEllipse(Cercle);
	pLibgraph->drawRectangle(rectInterieur);
	pLibgraph->setPen(MakeARGB(0, 0, 0, 0), 1.0f);

	pLibgraph->setSolidBrush(MakeARGB(255, 255, 0, 0));//en rouge
	pLibgraph->drawEllipse(Cercle);
	pLibgraph->drawRectangle(Jauge);
	

	pLibgraph->setSolidBrush(MakeARGB(0, 0, 0, 0));//on remet en noir sans remplissage
	pLibgraph->setPen(MakeARGB(255, 0, 0, 0), 1.0f);

	//on arrondit la valeur
	std::stringstream ss;
	ss << std::fixed << std::setprecision(2) << m_tempMoy;

	//Afficher la température en haut du batton
	std::string text = ss.str();
	CText temperatureText(text, MakeARGB(255, 0, 0, 0), 20, CSize{ 0,0 });
	temperatureText.draw({ 0, Cercle.m_ptTopLeft.m_fY + 20.f},true, 50.0f, Jauge.m_ptTopLeft.m_fX);
	m_TTitre.draw({ 0,rectExterieur.m_ptTopLeft.m_fY + rectExterieur.m_szSize.m_fHeight }, true, m_fWidth, rectExterieur.m_ptTopLeft.m_fX);

	
}
