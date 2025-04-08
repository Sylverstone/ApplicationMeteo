#pragma once
#include "incLibGraph2.h"
using namespace LibGraph2;

/*
Structure virtual pure représentant un Composents de l'application.
Ces composants ont tous un rect par défaut, et ils peuvent tous être dessiné, et avoir des collisions avec d'autres rect.
*/
struct CObjetGraphique
{
protected:

	float m_x = 0.f;
	float m_y = 0.f;
	float m_fWidth;
	float m_fHeight;
	//Servira a trié les objets graphiques celon cette propriété. Un peu comme le Z-index du CSS
	int priorite = 0;

public:
	
	//SETTERS
	void setX(float nx) { m_x = nx; }
	void setY(float ny) { m_y = ny; }

	//GETTERS
	int getPriorite() const { return priorite; }
	//Récuperer l'y du bas de l'objet graphique. Utile pour dessiner en bas de celui-ci
	float bottom() const { return m_y + m_fHeight; }
	float X() const { return m_x; }
	float Y() const { return m_y; }
	float Width() const { return m_fWidth; }
	float Height() const { return m_fHeight; }
	CRectangle getRect() const { return CRectangle{ CPoint{m_x,m_y},CSize{m_fWidth,m_fHeight} }; }

	//Se produit quand l'utilisateur intéragit avev l'élément
	virtual void interact(float x = 0, float y = 0) = 0;
	//Dessine l'élément
	virtual void draw() const = 0;
	//Verifie la collision avec l'éléments
	virtual bool collide(CRectangle rect) const;

};

