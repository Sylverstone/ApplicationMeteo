#include "Date.h"

CDate::CDate(std::string strDate)
{
	std::string sAnnee;
	std::string sMois;
	int i = 0;
	for (i; i < 4; i++)
		sAnnee += strDate[i];

	for (i; i < strDate.size(); i++)
		sMois += strDate[i];

	this->m_Annee = std::stoi(sAnnee);
	this->m_Mois = std::stoi(sMois);
}
