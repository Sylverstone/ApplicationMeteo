#include "Thermometre.h"

#include <string>

CThermometre::CThermometre(float tempMoy, float tempMax) {
	m_tempMoy = tempMoy;
	m_hauteurJauge = (tempMoy * 130) / tempMax;//hauteur max de 130
}

void CThermometre::afficher() {
	ILibGraph2* pLibgraph = GetLibGraph2();
	pLibgraph->setPen(MakeARGB(0, 0, 0, 0),1.0f);

	pLibgraph->setSolidBrush(MakeARGB(255, 180, 180, 180));//en gris
	pLibgraph->drawEllipse(rectExterieur);

	pLibgraph->setSolidBrush(MakeARGB(255, 255, 255, 255));//en blanc
	pLibgraph->drawRectangle(rectInterieur);

	pLibgraph->setSolidBrush(MakeARGB(255, 255, 0, 0));//en rouge
	pLibgraph->drawEllipse(Cercle);
	pLibgraph->drawRectangle(Jauge);
	

	pLibgraph->setSolidBrush(MakeARGB(0, 0, 0, 0));//on remet en noir sans remplissage
	pLibgraph->setPen(MakeARGB(255, 0, 0, 0), 1.0f);

	// A finir 
	std::string texte = std::to_string(m_tempMoy);
	pLibgraph->drawString(texte, CPoint(960.0f, 90.0f));
	
}
