#pragma once

#include <memory>
#include <set>
#include <utility>
#include "CDonne.h"
#include "Date.h"
#include <array>

using pDonne = std::shared_ptr<CDonne>;
using groupedData_t = std::set<std::pair<std::array<int, 2>, float>>;

//trié par ordre croissant d'année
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


	groupedData_t getGroupedData(size_t yearPerData = 10);
	//fonctions membres
	void addDonne(pDonne val) { m_sDonnes.insert(val); }
	float moyenneTemp();
	sDonne::iterator lookForData(int anneeDepart);

private:
	sDonne m_sDonnes;
};