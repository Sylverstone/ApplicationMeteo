#pragma once

#include <memory>
#include "Date.h"

class CDonne
{
public:
	using pDate = std::shared_ptr<CDate>;

	CDonne(pDate date, float temp) { m_date = date; m_temperature = temp; }//constructeur

	//getters
	pDate getDate() { return m_date; }
	float getTemp() { return m_temperature; }

private:
	pDate m_date;
	float m_temperature;
};
