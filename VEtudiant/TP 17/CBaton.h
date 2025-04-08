#pragma once

#include <set>
#include "CDonne.h"
#include "Station.h"
#include "incLibGraph2.h"

using pDonne = std::shared_ptr<CDonne>;
using namespace LibGraph2;

class CBatton
{
public:

	CBatton(ARGB couleur, float temp, float tempMax, std::set<pDonne, trierParAnne> plage, float moyenne,float x = 0, float y =0,int anneeDepart = 2006,int mois = 1);

	inline static const float m_fWidth = 20.f;
	//getters
	float getHauteur() const { return m_hauteur; }
	float getWidth() const { return CBatton::m_fWidth; }
	float getMoyenne() const { return m_moyenne; }
	int getMois() const { return m_imois; }
	int getAnneeDepart() const { return m_ianneeDepart; }
	float X() { return x; }
	float Y() { return y; }

	//SETTERS
	void setX(float nx) { x = nx; }
	void setY(float ny) { y = ny; }

	bool collision(CRectangle rect);
	ARGB getCouleur() { return m_couleur; }
	std::set<pDonne, trierParAnne> getPlage() { return m_sPlage; }

private:

	float x;
	float y;
	float m_hauteur = 0;
	int m_ianneeDepart;
	int m_imois;
	std::set<pDonne, trierParAnne> m_sPlage;
	float m_moyenne;
	ARGB m_couleur;
};
