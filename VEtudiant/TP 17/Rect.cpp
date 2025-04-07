#include "Rect.h"



CRect::CRect(ARGB couleur, float temp, float tempMax, std::set<pDonne, trierParAnne> plage, float moyenne) {
	m_couleur = couleur;
	m_hauteur = static_cast<int> (std::round((temp * 250) / tempMax));
	m_moyenne = moyenne;
	m_sPlage = plage;
}
