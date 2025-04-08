#pragma once
#include <string>
class CDate
{
	int m_Mois;
	int m_Annee;

public:

	//Constructeur qui sert a initié la date pour le fichier excel
	CDate(std::string strDate);
	//Constructeur qui sert a initié la Date quand on a déjà les données en clair
	CDate(int annee, int mois) : m_Mois{ mois }, m_Annee{ annee } {};

	//GETTERS
	int getMois() const { return m_Mois; };
	int getAnnee() const { return m_Annee; };
};

