#pragma once

#include "CObjetGraphique.h"
#include "Rect.h"
#include <memory>
#include "Station.h"
#include <string>
#include "Text.h"

enum LegendGraphique
{
	decennie,
	annee,
	mois
};

class CGraph : public CObjetGraphique
{
	float spaceBetweenElement = 52.f;
	size_t nbYearInGroups;
	std::shared_ptr<CStation> m_station;

	using m_vCBatton_t = std::vector<std::shared_ptr<CBatton>>;
	using pLastData_t = std::shared_ptr<CStation::sDonne>;
	//Vecteur de pointeur vers CRect
	m_vCBatton_t m_vPRect;
	LegendGraphique legend = decennie;
	CStation::sDonne data = {};
	//Représente la donnée du graphique a l'état initial
	pLastData_t pLastData = nullptr;
	bool moveGraph = false;

public :

	void setMoveGraph(bool nMoveGraph) { moveGraph = nMoveGraph; }
	bool getMoveGraph() const { return moveGraph; }

	CGraph(const CStation::sDonne& setPDonne, size_t nbYearPerGroups, const CStation& station, float x = 0, float y = 0);

	void calculm_vPrect(CStation::sDonne newData, std::shared_ptr<CStation> station, bool canZoom = true, bool inConstructor = false);
	
	void setNbYearInGroups(size_t nNb)
	{
		nbYearInGroups = nNb;
		data = m_station->getGroupedData(nbYearInGroups);
		calculm_vPrect(data, m_station, true);
	}

	size_t& getNbYearInGroups() { return nbYearInGroups; }

	void CalculSize() {
		m_fWidth = (20.f + spaceBetweenElement) * (static_cast<float>(m_vPRect.size() - 1));
	};

	void interact(float x, float y);

	pLastData_t getLastData() const { return pLastData; }

	void clear(){ m_vPRect = {}; }

	void updateLegend()
	{
		if (legend != mois)
			legend = LegendGraphique((int)legend + 1);
	}

	void GoBackData()
	{
		if (pLastData != nullptr)//si oui alors on reviens en arrière
		{
			calculm_vPrect(*pLastData, m_station, true);
			getLastData() = nullptr;
		}
	}
	
	void draw() const;
	CStation::sDonne getSDonne() const { return data; }
	m_vCBatton_t getvBatton() const { return m_vPRect; }
};

