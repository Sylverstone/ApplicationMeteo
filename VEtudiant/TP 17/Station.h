#pragma once

#include <memory>
#include <set>
#include "CDonne.h"

class CStation
{
public:
	using pDonne = std::shared_ptr<CDonne>;
	using sDonne = std::set<pDonne>;

	//getters
	sDonne getDonnes() { return m_sDonnes; }
	float getMax();

	//fonctions membres
	void addDonne(pDonne val) { m_sDonnes.insert(val); }
	float moyenneTemp();

private:
	sDonne m_sDonnes;
};