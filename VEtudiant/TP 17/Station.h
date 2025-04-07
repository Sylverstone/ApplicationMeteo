#pragma once

#include <memory>
#include <set>
#include "CDonne.h"

using pDonne = std::shared_ptr<CDonne>;

struct trierParAnne
{
	bool operator()(pDonne a, pDonne b) const
	{
		if (a->getDate()->getAnnee() == b->getDate()->getAnnee())
			return a < b;
		return a->getDate()->getAnnee() < b->getDate()->getAnnee();
	}
};

class CStation
{
public:
	
	using sDonne = std::set<pDonne, trierParAnne>;

	//getters
	sDonne getDonnes() { return m_sDonnes; }
	float getMax();

	//fonctions membres
	void addDonne(pDonne val) { m_sDonnes.insert(val); }
	float moyenneTemp();

private:
	sDonne m_sDonnes;
};