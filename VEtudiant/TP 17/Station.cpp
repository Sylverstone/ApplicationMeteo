
#include "Station.h"
#include <iostream>
#include <vector>

float CStation::moyenneTemp() const{
	float moyenne;
	float sum = 0;
	std::set<pDonne>::iterator it = m_sDonnes.begin();

	for (it; it != m_sDonnes.end(); it++)//on parcours le set
	{
		sum += (*it)->getTemp();
	}

	moyenne = sum / static_cast<float>(m_sDonnes.size());
	return moyenne;
}

pDonne CStation::lookForData(int anneeDepart) const
{
	for (auto it = m_sDonnes.begin(); it != m_sDonnes.end(); it++)
		if ((*it)->getDate()->getAnnee() == anneeDepart)
			return *it;		
	return nullptr;
}

float CStation::getMax(const sDonne& donne)
{
	float max = (*donne.begin())->getTemp();
	for (auto it = donne.begin(); it != donne.end(); it++)
	{
		if ((*it)->getTemp() > max)
			max = (*it)->getTemp();
	}
	return max;	
}

float CStation::getMoyenne(const sDonne& donne)
{
	float somme = 0;
	for (auto it = donne.begin(); it != donne.end(); it++)
	{
		somme += (*it)->getTemp();
	}
	return somme / donne.size();

}

float CStation::getAvgGBWarming(const sDonne& donne)
{
	float sommeGB = 0;
	for (auto it = ++donne.begin(); it != donne.end(); it++)
	{
		sommeGB += (*it)->getTemp() - (*(--it))->getTemp();
		it++;
	}
	return sommeGB / (donne.size() - 1);
}


float CStation::getMax() const {
	float max = -FLT_MAX;//valeur minimum des floats
	std::set<pDonne>::iterator it = m_sDonnes.begin();

	for (it; it != m_sDonnes.end(); it++)//parcours des valeurs
	{
		if ((*it)->getTemp() > max)
			max = (*it)->getTemp();
	}

	return max;
}

void addDataToGroupedData(CStation::sDonne& data, int anneeDepart, float moyenneTemp)
{
	data.insert(std::make_shared<CDonne>(std::make_shared<CDate>(anneeDepart,1), moyenneTemp));
}

CStation::sDonne CStation::getGroupedData(size_t yearPerData) const
{
	CStation::sDonne data;
	int anneeDepart = 1896;
	int annee = anneeDepart;
	int changementAnnee = 0;	
	float sumTemp = 0;
	float nbElementInSumTemp = 0;
	int nbData = 0;
	sDonne::iterator it = m_sDonnes.begin();
	
	for (it; it != m_sDonnes.end(); it++)
	{
		if ((*it)->getDate()->getAnnee() != annee)
		{
			annee = (*it)->getDate()->getAnnee();
			++changementAnnee;
			if (changementAnnee == yearPerData - 1)
			{
				addDataToGroupedData(data, anneeDepart,sumTemp / nbElementInSumTemp);
				anneeDepart = annee + 1;
				sumTemp = 0;
				nbElementInSumTemp = 0;
				changementAnnee = -1;
			}		
		}
		sumTemp += (*it)->getTemp();
		nbElementInSumTemp++;
	}

	if(annee != anneeDepart)
		addDataToGroupedData(data, anneeDepart, sumTemp / nbElementInSumTemp);

	return data;
}

CStation::sDonne CStation::getDataDecennie(int anneeCible, size_t yearPerDecade) const
{
	sDonne data;
	
	sDonne::iterator it = m_sDonnes.find(lookForData(anneeCible));
	int changementAnnee = 0;
	int annee = anneeCible;
	float sumTemp = 0;
	int nbElementInSumTemp = 0;
	for (it; changementAnnee <  yearPerDecade  && it != m_sDonnes.end(); it++)
	{
		if ((*it)->getDate()->getAnnee() != annee)
		{
			changementAnnee++;
			data.insert(std::make_shared<CDonne>(std::make_shared<CDate>(annee, 1), sumTemp / nbElementInSumTemp));
			annee = (*it)->getDate()->getAnnee();
		}
		sumTemp += (*it)->getTemp();
		nbElementInSumTemp++;
	}
	if (it == m_sDonnes.end())
		data.insert(std::make_shared<CDonne>(std::make_shared<CDate>(annee, 1), sumTemp / nbElementInSumTemp));
	return data;
}

CStation::sDonne CStation::getDataAnne(int anneeCible) const
{
	sDonne data;
	sDonne::iterator it = m_sDonnes.find(lookForData(anneeCible));
	if ((*it)->getDate()->getMois() != 1)
		std::cout << "first month is not 1\nYear : " << (*it)->getDate()->getAnnee() << "\n";
	int annee = anneeCible;
	while (annee == anneeCible && it != m_sDonnes.end())
	{
		data.insert(std::make_shared<CDonne>(std::make_shared<CDate>(annee, (*it)->getDate()->getMois()),(*it)->getTemp()));		
		annee = (*it)->getDate()->getAnnee();
		it++;
	}

	return data;
}

