#pragma once

#include <set>
#include "CDonne.h"
#include "Station.h"
#include "incLibGraph2.h"

using pDonne = std::shared_ptr<CDonne>;
using namespace LibGraph2;

class CRect
{
public:

	CRect(ARGB couleur, float temp, float tempMax, std::set<pDonne, trierParAnne> plage, float moyenne);

	//getters
	unsigned int getHauteur() { return m_hauteur; }
	float getMoyenne() { return m_moyenne; }
	ARGB getCouleur() { return m_couleur; }
	std::set<pDonne, trierParAnne> getPlage() { return m_sPlage; }

private:
	unsigned int m_hauteur = 0;
	std::set<pDonne, trierParAnne> m_sPlage;
	float m_moyenne;
	ARGB m_couleur = (255, 0, 0);
};
