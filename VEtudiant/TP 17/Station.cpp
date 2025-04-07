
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
