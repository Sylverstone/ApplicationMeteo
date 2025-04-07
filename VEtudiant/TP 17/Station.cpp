
#include "Station.h"


float CStation::moyenneTemp() {
	float moyenne;
	double sum = 0;
	std::set<pDonne>::iterator it = m_sDonnes.begin();

	for (it; it != m_sDonnes.end(); it++)//on parcours le set
	{
		sum += (*it)->getTemp();
	}

	moyenne = sum / m_sDonnes.size();
	return moyenne;
}

CStation::sDonne::iterator CStation::lookForData(int anneeDepart)
{
	for (auto it = m_sDonnes.begin(); it != m_sDonnes.end(); it++)
	{
		if ((*it)->getDate()->getAnnee() == anneeDepart)
		{
			return it;
		}
	}
	return m_sDonnes.end();
}


float CStation::getMax() {
	float max = -FLT_MAX;//valeur minimum des floats
	std::set<pDonne>::iterator it = m_sDonnes.begin();

	for (it; it != m_sDonnes.end(); it++)//parcours des valeurs
	{
		if ((*it)->getTemp() > max)
			max = (*it)->getTemp();
	}

	return max;
}

std::set<std::pair<std::array<int, 2>, float>> CStation::getGroupedData(int anneDepart, size_t yearPerData)
{
	std::set<std::pair<std::array<int, 2>, float>> data;
	int anneeDepart = 1896;
	int annee = anneeDepart;
	int changementAnnee = 0;	
	std::array<int, 2> arr;
	std::pair<std::array<int, 2>, float> dataToAdd = std::make_pair(arr, 0.f);
	float sumTemp = 0;
	float nbElementInSumTemp = 0;
	int nbData = 0;

	sDonne::iterator it = m_sDonnes.begin();
	for (it; it != m_sDonnes.end(); it++)
	{
		if ((*it)->getDate()->getAnnee() != annee)
		{
			annee = (*it)->getDate()->getAnnee();
			changementAnnee++;
			if (changementAnnee == yearPerData)
			{
				sumTemp = 0;
				nbElementInSumTemp = 0;
				changementAnnee = 0;
				arr[0] = anneeDepart;
				arr[1] = annee;
				anneeDepart = annee;
				data.insert(std::make_pair(arr, sumTemp / nbElementInSumTemp));		
			}			
		}
		sumTemp += (*it)->getTemp();
		nbElementInSumTemp++;
	}

	return data;
}
