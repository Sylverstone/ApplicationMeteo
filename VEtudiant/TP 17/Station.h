#pragma once

#include <memory>
#include <set>
#include <utility>
#include <array>
#include "CDonne.h"
#include "Date.h"
#include <vector>
#include <iostream>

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
	
	inline static const float maxHeight = 250.f;
	using sDonne = std::set<pDonne, trierParAnne>;

	//getters
	sDonne getDonnes() { return m_sDonnes; }
	float getMax();

	static float getMax(const sDonne& donne)
	{
		float max = (*donne.begin())->getTemp();
		for (auto it = donne.begin(); it != donne.end(); it++)
		{
			if ((*it)->getTemp() > max)
				max = (*it)->getTemp();
		}
		return max;
	}

	static float getMoyenne(const sDonne& donne)
	{
		float somme = 0;
		for (auto it = donne.begin(); it != donne.end(); it++)
		{
			somme += (*it)->getTemp();
		}
		return somme / donne.size();
	}
	
	sDonne getGroupedData(size_t yearPerData = 10);
	sDonne getDataDecennie(int anneeCible, size_t yearPerData = 10);
	//fonctions membres
	void addDonne(pDonne val) { m_sDonnes.insert(val); }
	float moyenneTemp();
	sDonne::iterator lookForData(int anneeDepart);

private:
	sDonne m_sDonnes;
};