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

//trié par ordre croissant d'année et mois les set de pDonne
struct trierParAnne
{
	bool operator()(pDonne a, pDonne b) const
	{
		if (a->getDate()->getAnnee() == b->getDate()->getAnnee())
		{
			if (a->getDate()->getMois() == b->getDate()->getMois())
				return a < b;
			return a->getDate()->getMois() < b->getDate()->getMois();
		}
		return a->getDate()->getAnnee() < b->getDate()->getAnnee();
	}
};

class CStation
{
public:
	
	inline static const float maxHeight = 250.f;
	using sDonne = std::set<pDonne, trierParAnne>;

	//GETTERS
	sDonne getDonnes() const { return m_sDonnes; }
	float getMax() const;
	//regrouper les données par groupe. Ex : groupe de 10ans, 14ans, 8ans
	sDonne getGroupedData(size_t yearPerData = 10) const;
	//Recuperer les données détails d'un groupe. Par exemple une décennie de 1900 à 1910 affichera les années de 1900 à 1910
	sDonne getDataDecennie(int anneeCible, size_t yearPerData = 10) const;
	//Récuperer les données détailler sur les années
	sDonne getDataAnne(int anneeCible) const;
	//Retourne le membre m_sDonnes
	sDonne getDonne() const { return m_sDonnes; }

	//fonctions membres
	void addDonne(pDonne val) { m_sDonnes.insert(val); }
	float moyenneTemp() const;
	pDonne lookForData(int anneeDepart) const;


	static float getMax(const sDonne& donne);

	static float getMoyenne(const sDonne& donne);

	static float getAvgGBWarming(const sDonne& donne);

private:
	sDonne m_sDonnes;
};