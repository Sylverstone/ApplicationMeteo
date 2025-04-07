#pragma once

#include <set>
#include "CDonne.h"
#include "incLibGraph2.h"

using pDonne = std::shared_ptr<CDonne>;
using namespace LibGraph2;

class CRect
{
public:

	CRect(ARGB couleur, float temp, float tempMax, std::set<pDonne> plage);

private:
	unsigned int m_hauteur;
	std::set<pDonne> m_sPlage;
	ARGB m_couleur = (255, 0, 0);
};
