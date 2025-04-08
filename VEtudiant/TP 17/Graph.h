#pragma once

#include "CObjetGraphique.h"
#include "CBaton.h"
#include <memory>
#include "Station.h"
#include <string>
#include "Text.h"

//Enumeration utilisé pour savoir dans quel stade ce trouve le graphique
enum LegendGraphique
{
	decennie,
	annee,
	mois
};

class CGraph : public CObjetGraphique
{
	using m_vCBatton_t = std::vector<std::shared_ptr<CBatton>>;
	using pLastData_t = std::shared_ptr<CStation::sDonne>;

	float spaceBetweenElement = 52.f;
	size_t nbYearInGroups;
	std::shared_ptr<CStation> m_station;

	//Vecteur de pointeur vers CRect
	m_vCBatton_t m_vPRect;
	LegendGraphique legend = decennie;
	CStation::sDonne data = {};
	//Représente la donnée du graphique a l'état initial
	pLastData_t pLastData = nullptr;
	bool moveGraph = false;

public :

	CGraph(const CStation::sDonne& setPDonne, size_t nbYearPerGroups, const CStation& station, float x = 0, float y = 0);

	//GETTERS
	CStation::sDonne getSDonne() const { return data; }
	m_vCBatton_t getvBatton() const { return m_vPRect; }
	bool getMoveGraph() const { return moveGraph; }
	std::shared_ptr<CStation> getStation() const { return m_station; }
	size_t& getNbYearInGroups() { return nbYearInGroups; }
	pLastData_t getLastData() const { return pLastData; }

	//SETTERS
	void setMoveGraph(bool nMoveGraph) { moveGraph = nMoveGraph; }
	void setNbYearInGroups(size_t nNb);
	void setLegend(LegendGraphique nLegend){ legend = nLegend;}
	void setLastData(CStation::sDonne data) { pLastData = std::make_shared<CStation::sDonne>(data); }

	void calculm_vPrect(CStation::sDonne newData);
	void CalculSize() {
		m_fWidth = (CBatton::m_fWidth + spaceBetweenElement) * (static_cast<float>(m_vPRect.size() - 2));
	};
	void interact(float x, float y);
	void clear(){ m_vPRect = {}; }

	void updateLegend()
	{
		if (legend != mois)
			legend = LegendGraphique((int)legend + 1);
	}

	void GoBackData();
	void draw() const;

};

