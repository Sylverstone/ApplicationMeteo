#include "CBaton.h"
#include <cmath>


CBatton::CBatton(ARGB couleur, float temp, float tempMax, std::set<pDonne, trierParAnne> plage, float moyenne, float x, float y,int anneeDepart,int mois) {
	
	m_hauteur = (temp * CStation::maxHeight) / tempMax;
	m_couleur = MakeARGB(255,std::fabs((m_hauteur * 200 / CStation::maxHeight)),0,0);
	m_moyenne = moyenne;
	m_sPlage = plage;
	this->x = x;
	this->y = y;
	m_imois = mois;
	m_ianneeDepart = anneeDepart;
}

bool CBatton::collision(CRectangle rect)
{
	
	return this->X() < rect.m_ptTopLeft.m_fX + rect.m_szSize.m_fWidth &&
		this->X() + this->getWidth() > rect.m_ptTopLeft.m_fX &&
		this->Y() < rect.m_ptTopLeft.m_fY + rect.m_szSize.m_fHeight &&
		this->Y() + this->getHauteur() > rect.m_ptTopLeft.m_fY;
}
