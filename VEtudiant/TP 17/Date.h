#pragma once
#include <string>
class CDate
{
	int m_Mois;
	int m_Annee;

public:

	CDate(std::string strDate);
	
	//GETTER
	int getMois() const { return m_Mois; };
	int getAnnee() const { return m_Annee; };
};

