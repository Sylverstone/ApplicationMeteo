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

	CRect(ARGB couleur, float temp, float tempMax, std::set<pDonne, trierParAnne> plage, float moyenne,float x = 0, float y =0);

	//getters
	float getHauteur() const { return m_hauteur; }
	float getWidth() const { return 20.f; }
	float getMoyenne() const { return m_moyenne; }
	float X() { return x; }
	float Y() { return y; }
	void setX(float nx) { x = nx; }
	void setY(float ny) { y = ny; }

	bool collision(CRectangle rect);
	ARGB getCouleur() { return m_couleur; }
	std::set<pDonne, trierParAnne> getPlage() { return m_sPlage; }

private:
	float x;
	float y;
	float m_hauteur = 0;
	std::set<pDonne, trierParAnne> m_sPlage;
	float m_moyenne;
	ARGB m_couleur = (255, 0, 0);
};
