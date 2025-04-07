#include "Rect.h"



CRect::CRect(ARGB couleur, float temp, float tempMax, std::set<pDonne, trierParAnne> plage, float moyenne, float x, float y) {
	m_couleur = couleur;
	m_hauteur = static_cast<int> (std::round((temp * 250) / tempMax));
	m_moyenne = moyenne;
	m_sPlage = plage;
	this->x = x;
	this->y = y;
}

bool CRect::collision(CRectangle rect)
{
	
	return this->X() < rect.m_ptTopLeft.m_fX + rect.m_szSize.m_fWidth &&
		this->X() + this->getWidth() > rect.m_ptTopLeft.m_fX &&
		this->Y() < rect.m_ptTopLeft.m_fY + rect.m_szSize.m_fHeight &&
		this->Y() + this->getHauteur() > rect.m_ptTopLeft.m_fY;
}
