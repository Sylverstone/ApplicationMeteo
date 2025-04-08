#include "Thermometre.h"

#include <string>
#include <sstream>
#include <iomanip>
#include "Text.h"

CThermometre::CThermometre(float tempMoy, float tempMax) {
	m_tempMoy = tempMoy;
	m_hauteurJauge = (tempMoy * 130) / tempMax;//hauteur max de 130
}

void CThermometre::afficher() {
	ILibGraph2* pLibgraph = GetLibGraph2();
	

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
	temperatureText.draw({ 0,240.0f },true, 50.0f, 950.0f);
	
}
